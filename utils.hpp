#ifndef AHMADKAMAMJI_RENDERER_UTILS_HPP_20251208
#define AHMADKAMAMJI_RENDERER_UTILS_HPP_20251208
#include <cstdint>
#include <fstream>
#include <vector>
#endif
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

void fillImageHeader(const HEADER &imageHeader, std::vector<uint8_t> &image);

void fillImageWithColor(pixelColor initilPixelColor, const HEADER &imageHeader,
                        std::vector<uint8_t> &image);

void writeFrameBufferToTGA(std::ofstream &imageFile,
                           std::vector<uint8_t> &image);

void setPixelColor(int x_coordinate, int y_coordinate, pixelColor color,
                   std::vector<uint8_t> &frameBuffer,
                   const HEADER &imageHeader);
void loadModelVerticesIntoBuffer(std::ifstream &model,
                                 std::vector<std::uint8_t> &frameBuffer,
                                 const HEADER &imageHeader,
                                 std::vector<modelPixelData> &pixelHistory);
void drawLine(int ax, int ay, int bx, int by,
              std::vector<std::uint8_t> &frameBuffer, pixelColor lineColor,
              const HEADER &imageHeader);

void fillTriangle(int ax, int ay, int bx, int by, int cx, int cy,
                  std::vector<std::uint8_t> &frameBuffer, pixelColor fillColor,
                  const HEADER &imageHeader);
void drawTriangle(int ax, int ay, int bx, int by, int cx, int cy,
                  std::vector<std::uint8_t> &frameBuffer, pixelColor lineColor,
                  const HEADER &imageHeader);
void drawMeshOnFrameBuffer(std::vector<std::uint8_t> &frameBuffer,
                           std::ifstream &model,
                           std::vector<modelPixelData> pixelHistory,
                           const HEADER &imageHeader);
