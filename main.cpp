#include <cstdint>
#include <fstream>
#include <iostream>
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
int main() {

  std::vector<uint8_t> frameBuffer;
  std::ofstream Image("test.tga", std::ios::binary);
  if (!Image.is_open()) {
    std::cerr << "Main: Failed to open Image for writing";
    return 1;
  }
  HEADER imageTestHeader = {0, 0, 2, 0, 0, 0, 0, 0, 64, 64, 32, 8};
  fillImageHeader(imageTestHeader, frameBuffer);
  fillImageWithColor({120, 0, 200, 255}, imageTestHeader, frameBuffer);
  // Test: Draw a small square
  setPixelColor(10, 10, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(10, 11, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(10, 12, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(10, 13, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(10, 10, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(11, 10, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(12, 10, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(13, 10, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(10, 13, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(11, 13, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(12, 13, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(13, 13, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(13, 10, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(13, 11, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(13, 12, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  setPixelColor(13, 13, {255, 255, 255, 255}, frameBuffer, imageTestHeader);
  writeFrameBufferToTGA(Image, frameBuffer);
  return 0;
}
