#include "utils.hpp"
#include <iostream>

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
  loadModelVerticesIntoBuffer(Model, frameBuffer, imageTestHeader,
                              pixelHistory);
  drawMeshOnFrameBuffer(frameBuffer, Model, pixelHistory, imageTestHeader);

  writeFrameBufferToTGA(Image, frameBuffer);
  return 0;
}
