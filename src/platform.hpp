#pragma once
// Small, Linux-only declarations for the SDL2 C ABI used by this game.
#include <cstdint>
struct Window;struct Renderer;struct Texture;struct RWops;
using U=uint32_t;
struct Audio {int freq; uint16_t format; uint8_t channels,silence; uint16_t samples,padding; U size; void (*callback)(void*,uint8_t*,int); void *user;};
struct Event { U type,time,window; uint8_t state,repeat,pad1,pad2; int scan,key; alignas(8) uint8_t tail[40]; };
extern "C" {
int SDL_Init(U); void SDL_Quit(); const char* SDL_GetError();
Window* SDL_CreateWindow(const char*,int,int,int,int,U);
void SDL_SetWindowMinimumSize(Window*,int,int);
int SDL_SetWindowFullscreen(Window*,U);
Renderer* SDL_CreateRenderer(Window*,int,U);
Texture* SDL_CreateTexture(Renderer*,U,int,int,int);
int SDL_UpdateTexture(Texture*,const void*,const void*,int);
int SDL_RenderSetLogicalSize(Renderer*,int,int);
int SDL_RenderClear(Renderer*); int SDL_RenderCopy(Renderer*,Texture*,const void*,const void*);
void SDL_RenderPresent(Renderer*);int SDL_PollEvent(Event*);
const uint8_t* SDL_GetKeyboardState(int*); void SDL_Delay(U);
int SDL_InitSubSystem(U);int SDL_OpenAudio(Audio*,Audio*);void SDL_PauseAudio(int);void SDL_CloseAudio();
RWops* SDL_RWFromFile(const char*,const char*);Audio* SDL_LoadWAV_RW(RWops*,int,Audio*,uint8_t**,U*);void SDL_FreeWAV(uint8_t*);
void SDL_DestroyWindow(Window*);void SDL_DestroyRenderer(Renderer*);void SDL_DestroyTexture(Texture*);
U SDL_GetWindowID(Window*);
int SDL_ShowCursor(int);
U SDL_GetMouseState(int*,int*);
void SDL_RenderWindowToLogical(Renderer*,int,int,float*,float*);
int SDL_PushEvent(Event*);
}
