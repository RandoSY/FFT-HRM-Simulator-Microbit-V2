#pragma once
#include <cstdint>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#define INPUT_PULLUP 2
#define LOW 0
#define HIGH 1
#define HEX 16
inline uint32_t millis(){static uint32_t v=0; return ++v;}
inline void delay(uint32_t){}
inline void pinMode(int,int){}
inline int digitalRead(int){return HIGH;}
struct SerialStub {
  void begin(unsigned long){}
  int available(){return 0;}
  int read(){return -1;}
  void print(const char*){}
  void print(char){}
  void print(bool){}
  void print(int){}
  void print(unsigned int){}
  void print(long){}
  void print(unsigned long){}
  void print(uint8_t,int){}
  void println(){}
  void println(const char*){}
  void println(char){}
  void println(bool){}
  void println(int){}
  void println(unsigned int){}
  void println(long){}
  void println(unsigned long){}
};
extern SerialStub Serial;
