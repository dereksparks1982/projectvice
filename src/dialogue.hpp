#pragma once
enum Line {
#define LINE(key,voice,words) key,
#include "lines.inc"
#undef LINE
 LineCount
};
constexpr const char* dialogue[]={
#define LINE(key,voice,words) words,
#include "lines.inc"
#undef LINE
};
struct Utterance {
 int id=-1,priority=0;
 V from;
 bool radio=false;
 double left=0;
 unsigned serial=0;
};
