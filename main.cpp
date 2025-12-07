#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>
#include <vector>
// TODO: Should refactor everything to multiple classes in multiple files after
// making sure everything works
typedef struct {
  uint8_t blue, green, red, attribute;
} pixelColor;

typedef struct {
  float x, y, z;
} modelPixelData;

typedef struct {
  char idlength;
  char colourmaptype;
  char datatypecode;
  short int colourmaporigin;
  short int colourmaplength;
  char colourmapdepth;
  short int x_origin;
  short int y_origin;
  short width;
  short height;
  char bitsperpixel;
  char imagedescriptor;
} HEADER;

void fillImageHeader(const HEADER &imageHeader, std::vector<uint8_t> &image) {
  image.push_back(imageHeader.idlength);
  image.push_back(imageHeader.colourmaptype);
  image.push_back(imageHeader.datatypecode);
  image.push_back(imageHeader.colourmaporigin & 0x00FF);
  image.push_back((imageHeader.colourmaporigin & 0xFF00) / 256);
  image.push_back(imageHeader.colourmaplength & 0x00FF);
  image.push_back((imageHeader.colourmaplength & 0xFF00) / 256);
  image.push_back(imageHeader.colourmapdepth);
  // Coordinates of the bottom left pixel
  image.push_back(imageHeader.x_origin & 0x00FF);
  image.push_back((imageHeader.x_origin & 0xFF00) / 256);
  image.push_back(imageHeader.y_origin & 0x00FF);
  image.push_back((imageHeader.y_origin & 0xFF00) / 256);
  // Width of the image
  image.push_back((imageHeader.width) & 0x00FF);
  image.push_back(((imageHeader.width) & 0xFF00) / 256);
  // Height of the image
  image.push_back((imageHeader.height & 0x00FF));
  image.push_back((imageHeader.height & 0xFF00) / 256);
  // Color Depth (Image pixel size)
  image.push_back(imageHeader.bitsperpixel);
  image.push_back(imageHeader.imagedescriptor);
}

void fillImageWithColor(pixelColor initilPixelColor, const HEADER &imageHeader,
                        std::vector<uint8_t> &image) {
  for (int i = 0; i < imageHeader.width; i++) {
    for (int j = 0; j < imageHeader.height; j++) {
      image.push_back(initilPixelColor.blue);
      image.push_back(initilPixelColor.green);
      image.push_back(initilPixelColor.red);
      image.push_back(initilPixelColor.attribute);
    }
  }
}

void writeFrameBufferToTGA(std::ofstream &imageFile,
                           std::vector<uint8_t> &image) {
  imageFile.write((const char *)image.data(), image.size());
  if (!imageFile) {
    std::cerr << "writeFrameBufferToTGA: Failed to write to file.\n";
  }
  imageFile.close();
}

void setPixelColor(int x_coordinate, int y_coordinate, pixelColor color,
                   std::vector<uint8_t> &frameBuffer,
                   const HEADER &imageHeader) {
  // Start from the byte with the number 18
  if (x_coordinate < 0 || x_coordinate >= imageHeader.width ||
      y_coordinate < 0 || y_coordinate >= imageHeader.height) {
    std::cerr << "setPixelColor: coordinates out of range\n";
    std::cerr << x_coordinate << " " << y_coordinate << "\n";
    return;
  }
  int pos = 18 + ((y_coordinate * imageHeader.width) + (x_coordinate)) *
                     (imageHeader.bitsperpixel / 8);
  if (pos + 3 > (int)frameBuffer.size()) {
    std::cerr << "setPixelColor: pixel is outside the frameBuffer boundries\n";
  }
  frameBuffer[pos] = color.blue;
  frameBuffer[pos + 1] = color.green;
  frameBuffer[pos + 2] = color.red;
  frameBuffer[pos + 3] = color.attribute;
}

void loadModelVerticesIntoBuffer(std::ifstream &model,
                                 std::vector<std::uint8_t> &frameBuffer,
                                 const HEADER &imageHeader,
                                 std::vector<modelPixelData> &pixelHistory) {
  if (!model) {
    std::cerr << "loadModelIntoBuffer: Error opening the model file!\n";
    return;
  }
  std::string line;
  modelPixelData pixelData;
  std::istringstream lineToParse;
  std::string lineType;
  while (std::getline(model, line)) {
    if (line.empty() || line[0] == '#')
      continue;
    lineToParse.clear();
    lineToParse.str("");
    lineToParse.str(line);
    if (lineToParse >> lineType) {
      if (lineType == "v") {
        lineToParse >> pixelData.x >> pixelData.y >> pixelData.z;
        float x_coordinate = (pixelData.x + 1.0f) * 0.5f * (imageHeader.width);
        float y_coordinate = (pixelData.y + 1.0f) * 0.5f * (imageHeader.height);
        if (x_coordinate < imageHeader.width &&
            y_coordinate < imageHeader.height)
          setPixelColor(x_coordinate, y_coordinate, {255, 255, 255, 255},
                        frameBuffer, imageHeader);
        pixelHistory.push_back({x_coordinate, y_coordinate, pixelData.z});
      }
    } else {
      std::cerr << "loadModelIntoBuffer: Error parsing the lines";
      return;
    }
  }
  model.clear();
  model.seekg(0);
}

void drawLine(int ax, int ay, int bx, int by,
              std::vector<std::uint8_t> &frameBuffer, pixelColor lineColor,
              const HEADER &imageHeader) {
  if (ax < 0 || ax >= imageHeader.width || ay < 0 || ay >= imageHeader.height) {
    std::cerr << "drawLine: starting coordinates are out of range\n";
    return;
  }

  if (bx < 0 || bx >= imageHeader.width || by < 0 || by >= imageHeader.height) {
    std::cerr << "drawLine: ending coordinates are out of range\n";
    return;
  }
  bool steep = std::abs(by - ay) > std::abs(bx - ax);

  if (steep) {
    std::swap(ax, ay);
    std::swap(bx, by);
  }

  if (ax > bx) {
    std::swap(ax, bx);
    std::swap(ay, by);
  }

  for (int x = ax; x <= bx; x++) {
    float t = 0;
    if (bx != ax) {
      t = (x - ax) / static_cast<float>(bx - ax);
    }
    int y = std::round(ay + t * (by - ay));
    if (steep)
      setPixelColor(y, x, lineColor, frameBuffer, imageHeader);
    else
      setPixelColor(x, y, lineColor, frameBuffer, imageHeader);
  }
}

void fillTriangle(int ax, int ay, int bx, int by, int cx, int cy,
                  std::vector<std::uint8_t> &frameBuffer, pixelColor fillColor,
                  const HEADER &imageHeader) {
  int maxX, maxY, minX, minY;
  maxX = std::max(std::max(ax, bx), cx);
  maxY = std::max(std::max(ay, by), cy);
  minX = std::min(std::min(ax, bx), cx);
  minY = std::min(std::min(ay, by), cy);
  bool edge1, edge2, edge3; // This is the result of plugging the test points
                            // into the 3 implicit line equations
  auto equation = [](int x, int y, int ax, int ay, int bx, int by) -> bool {
    int a = -1 * (by - ay);
    int b = bx - ax;
    int c = (-1 * a * ax) + (-1 * b * ay);
    return ((a * x) + (b * y) + c) < 0;
  };
  for (int i = minY + 1; i < maxY; i++) {
    for (int j = minX + 1; j < maxX; j++) {
      edge1 = equation(j, i, ax, ay, bx, by);
      edge2 = equation(j, i, bx, by, cx, cy);
      edge3 = equation(j, i, cx, cy, ax, ay);
      if (edge1 && edge2 && edge3)
        setPixelColor(j, i, fillColor, frameBuffer, imageHeader);
    }
  }
}

void drawTriangle(int ax, int ay, int bx, int by, int cx, int cy,
                  std::vector<std::uint8_t> &frameBuffer, pixelColor lineColor,
                  const HEADER &imageHeader) {
  drawLine(ax, ay, bx, by, frameBuffer, lineColor, imageHeader);
  drawLine(bx, by, cx, cy, frameBuffer, lineColor, imageHeader);
  drawLine(cx, cy, ax, ay, frameBuffer, lineColor, imageHeader);
}

void drawMeshOnFrameBuffer(std::vector<std::uint8_t> &frameBuffer,
                           std::ifstream &model,
                           std::vector<modelPixelData> pixelHistory,
                           pixelColor lineColor, const HEADER &imageHeader) {
  if (!model) {
    std::cerr << "loadModelIntoBuffer: Error opening the model file!\n";
    return;
  }
  std::string line;
  std::istringstream lineToParse;
  std::string lineType;
  while (std::getline(model, line)) {
    if (line.empty() || line[0] == '#' || line[0] != 'f')
      continue;
    lineToParse.clear();
    lineToParse.str("");
    lineToParse.str(line);
    std::string a, b, c;
    if (lineToParse >> lineType) {
      if (lineType == "f") {
        lineToParse >> a >> b >> c;
        auto parseVertex = [](std::string s) -> int {
          size_t p1 = s.find('/');
          if (p1 == std::string::npos)
            return std::stoi(s);
          return std::stoi(s.substr(0, p1));
        };
        int aIndex, bIndex, cIndex;
        if (!a.empty() && !b.empty() && !c.empty()) {
          aIndex = parseVertex(a) - 1;
          bIndex = parseVertex(b) - 1;
          cIndex = parseVertex(c) - 1;
        }
        // This check ensure that only pixels in the pixelHistory are accessed
        if (aIndex > (int)pixelHistory.size() - 1 ||
            bIndex > (int)pixelHistory.size() - 1 ||
            cIndex > (int)pixelHistory.size() - 1)
          continue;
        int ax = pixelHistory[aIndex].x;
        int ay = pixelHistory[aIndex].y;
        int bx = pixelHistory[bIndex].x;
        int by = pixelHistory[bIndex].y;
        int cx = pixelHistory[cIndex].x;
        int cy = pixelHistory[cIndex].y;

        // This check is used to exclude any vertex outside the viewport
        if (ax >= imageHeader.width || bx >= imageHeader.width ||
            cx >= imageHeader.width || ay >= imageHeader.height ||
            by >= imageHeader.height || cy >= imageHeader.height)
          continue;
        drawTriangle(ax, ay, bx, by, cx, cy, frameBuffer, lineColor,
                     imageHeader);
      }
    }
  }
}

int main() {

  std::vector<uint8_t> frameBuffer;
  std::vector<modelPixelData> pixelHistory;
  std::ofstream Image("test.tga", std::ios::binary);
  std::ifstream Model("model.obj");
  if (!Image.is_open()) {
    std::cerr << "Main: Failed to open Image for writing";
    return 1;
  }
  if (!Model.is_open()) {
    std::cerr << "Main: Failed to read model file";
    return 1;
  }
  HEADER imageTestHeader = {0, 0, 2, 0, 0, 0, 0, 0, 150, 150, 32, 8};
  fillImageHeader(imageTestHeader, frameBuffer);
  fillImageWithColor({0, 0, 0, 255}, imageTestHeader, frameBuffer);
  // Test: Draw a small square
  // loadModelVerticesIntoBuffer(Model, frameBuffer, imageTestHeader,
  //                           pixelHistory);
  // drawMeshOnFrameBuffer(frameBuffer, Model, pixelHistory, imageTestHeader);

  drawTriangle(7, 45, 35, 100, 45, 60, frameBuffer, {0, 0, 255, 255},
               imageTestHeader);
  drawTriangle(120, 35, 90, 5, 45, 110, frameBuffer, {0, 255, 0, 255},
               imageTestHeader);
  drawTriangle(115, 83, 80, 90, 85, 120, frameBuffer, {255, 0, 0, 255},
               imageTestHeader);
  fillTriangle(7, 45, 35, 100, 45, 60, frameBuffer, {0, 0, 255, 255},
               imageTestHeader);
  fillTriangle(120, 35, 90, 5, 45, 110, frameBuffer, {0, 255, 0, 255},
               imageTestHeader);
  fillTriangle(115, 83, 80, 90, 85, 120, frameBuffer, {255, 0, 0, 255},
               imageTestHeader);

  writeFrameBufferToTGA(Image, frameBuffer);
  return 0;
}
