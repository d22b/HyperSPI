// Host-side regression test for the d22b build. Use the flags from platformio.ini.
#include <cstdint>
#include <cassert>
#include <vector>
using TaskHandle_t = void*;
using xSemaphoreHandle = void*;
using ColorDefinition = int;
constexpr int MAX_BUFFER = 1024;
struct Stats { void increaseShow() {} } statistics;
struct Strip {
    std::vector<int> pixels;
    int pin;
    Strip(int size, int gpio = -1) : pixels(size, -1), pin(gpio) {}
    void Begin() {}
    bool CanShow() { return true; }
    void Show(bool) {}
    void SetPixelColor(int index, int color) { pixels.at(index) = color; }
};
#define LED_DRIVER Strip
#define LED_DRIVER2 Strip
#include "../include/base.h"
int main() {
    base.initLedStrip(198);
    auto a = base.getLedStrip1();
    auto b = base.getLedStrip2();
    assert(a && b && a->pin == 16 && b->pin == 7);
    assert(a->pixels.size() == 87 && b->pixels.size() == 111);
    for (int i = 0; i < 198; ++i) {
        int value = i;
        bool more = base.setStripPixel(i, value);
        assert(more == (i < 197));
    }
    for (int i = 0; i < 87; ++i) assert(a->pixels.at(i) == i);
    for (int i = 0; i < 111; ++i) assert(b->pixels.at(i) == 197 - i);
}
