#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <utility>
#include <vector>
// TODO: Should refactor everything to multiple classes in multiple files after
// making sure everything works
typedef struct {
  uint8_t blue, green, red, attribute;
} pixelColor;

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
    return;
  }
  int pos = 18 + ((y_coordinate * imageHeader.width) + (x_coordinate)) *
                     (imageHeader.bitsperpixel / 8);
  if (pos > (int)frameBuffer.size()) {
    std::cerr << "setPixelColor: pixel is outside the frameBuffer boundries\n";
  }
  frameBuffer[pos] = color.blue;
  frameBuffer[pos + 1] = color.green;
  frameBuffer[pos + 2] = color.red;
  frameBuffer[pos + 3] = color.attribute;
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
  if (ax > bx) {
    std::swap(ax, bx);
    std::swap(ay, by);
  }
  if (steep) {
    std::swap(ax, ay);
    std::swap(bx, by);
  }
  for (int x = ax; x <= bx; x++) {
    float t = (x - ax) / static_cast<float>(bx - ax);
    int y = std::round(ay + t * (by - ay));
    if (steep)
      setPixelColor(y, x, lineColor, frameBuffer, imageHeader);
    else
      setPixelColor(x, y, lineColor, frameBuffer, imageHeader);
  }
}
int main() {

  std::vector<uint8_t> frameBuffer;
  std::ofstream Image("test.tga", std::ios::binary);
  if (!Image.is_open()) {
    std::cerr << "Main: Failed to open Image for writing";
    return 1;
  }
  HEADER imageTestHeader = {0, 0, 2, 0, 0, 0, 0, 0, 64, 64, 32, 8};
  fillImageHeader(imageTestHeader, frameBuffer);
  fillImageWithColor({0, 0, 0, 255}, imageTestHeader, frameBuffer);
  // Test: Draw a small square
  drawLine(7, 3, 12, 37, frameBuffer, {255, 0, 0, 255}, imageTestHeader);
  drawLine(62, 53, 12, 37, frameBuffer, {0, 255, 0, 255}, imageTestHeader);
  drawLine(62, 53, 7, 3, frameBuffer, {255, 255, 255, 255}, imageTestHeader);
  drawLine(7, 3, 62, 53, frameBuffer, {0, 0, 255, 255}, imageTestHeader);
  writeFrameBufferToTGA(Image, frameBuffer);
  return 0;
}
