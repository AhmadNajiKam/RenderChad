#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>

typedef struct {
  uint8_t blue, green, red;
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

std::vector<uint8_t> image;

void fillImageHeader(const HEADER &imageHeader) {
  image.push_back(0);
  image.push_back(0);
  image.push_back(2);
  image.push_back(0);
  image.push_back(0);
  image.push_back(0);
  image.push_back(0);
  image.push_back(0);
  // Coordinates of the bottom left pixel
  image.push_back(0);
  image.push_back(0);
  image.push_back(0);
  image.push_back(0);
  // Width of the image
  image.push_back((imageHeader.width) & 0x00FF);
  image.push_back(((imageHeader.width) & 0xFF00) / 256);
  // Height of the image
  image.push_back((imageHeader.height & 0x00FF));
  image.push_back((imageHeader.height & 0xFF00) / 256);
  // Color Depth (Image pixel size)
  image.push_back(0x18);
  image.push_back(0);
}

void initilizeImage(std::ofstream &imageFile, pixelColor initilPixelColor,
                    const HEADER &imageHeader) {
  for (int i = 0; i < imageHeader.width; i++) {
    for (int j = 0; j < imageHeader.height; j++) {
      image.push_back(initilPixelColor.blue);
      image.push_back(initilPixelColor.green);
      image.push_back(initilPixelColor.red);
    }
  }
  imageFile.write((const char *)image.data(), image.size());
  if (!imageFile) {
    std::cerr << "Error: Failed to write to file.\n";
    return;
  }
}
int main() {
  std::ofstream Image("test.tga", std::ios::binary);
  if (!Image.is_open()) {
    std::cerr << "Failed to open Image for writing";
    return 1;
  }
  HEADER imageTestHeader = {0, 0, 0, 0, 0, 0, 0, 0, 720, 680, 24, 0};
  fillImageHeader(imageTestHeader);
  initilizeImage(Image, {0, 0, 255}, imageTestHeader);

  return 0;
}
