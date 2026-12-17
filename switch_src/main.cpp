#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <switch.h>
#include <algorithm>
#include <cstdint>
#include <map>
#include <string>
#include "app.hpp"

namespace {
struct Glyph { char c; uint8_t rows[7]; };
static const Glyph kFont[] = {
 {'A',{14,17,17,31,17,17,17}}, {'B',{30,17,17,30,17,17,30}},
 {'C',{14,17,16,16,16,17,14}}, {'D',{30,17,17,17,17,17,30}},
 {'E',{31,16,16,30,16,16,31}}, {'F',{31,16,16,30,16,16,16}},
 {'G',{14,17,16,23,17,17,15}}, {'H',{17,17,17,31,17,17,17}},
 {'I',{14,4,4,4,4,4,14}}, {'J',{7,2,2,2,18,18,12}},
 {'K',{17,18,20,24,20,18,17}}, {'L',{16,16,16,16,16,16,31}},
 {'M',{17,27,21,21,17,17,17}}, {'N',{17,25,25,21,19,19,17}},
 {'O',{14,17,17,17,17,17,14}}, {'P',{30,17,17,30,16,16,16}},
 {'Q',{14,17,17,17,21,18,13}}, {'R',{30,17,17,30,20,18,17}},
 {'S',{15,16,16,14,1,1,30}}, {'T',{31,4,4,4,4,4,4}},
 {'U',{17,17,17,17,17,17,14}}, {'V',{17,17,17,17,17,10,4}},
 {'W',{17,17,17,21,21,21,10}}, {'X',{17,17,10,4,10,17,17}},
 {'Y',{17,17,10,4,4,4,4}}, {'Z',{31,1,2,4,8,16,31}},
 {'0',{14,17,19,21,25,17,14}}, {'1',{4,12,4,4,4,4,14}},
 {'2',{14,17,1,2,4,8,31}}, {'3',{30,1,1,14,1,1,30}},
 {'4',{2,6,10,18,31,2,2}}, {'5',{31,16,16,30,1,1,30}},
 {'6',{14,16,16,30,17,17,14}}, {'7',{31,1,2,4,8,8,8}},
 {'8',{14,17,17,14,17,17,14}}, {'9',{14,17,17,15,1,1,14}},
 {'>',{16,8,4,2,4,8,16}}, {'-',{0,0,0,31,0,0,0}},
 {':',{0,4,4,0,4,4,0}}, {'.',{0,0,0,0,0,12,12}},
 {'?',{14,17,1,2,4,0,4}}, {' ',{0,0,0,0,0,0,0}}
};

static char translitOne(const unsigned char*& p) {
    unsigned char c = *p++;
    if (c < 0x80) return (char)c;
    unsigned int cp = c & 0x1f;
    if (*p && ((*p & 0xc0) == 0x80)) cp = (cp << 6) | (*p++ & 0x3f);
    if (cp >= 0x410 && cp <= 0x44f) {
        static const char translit[64] = {
            'A','B','V','G','D','E','Z','Z','I','Y','K','L','M','N','O','P',
            'R','S','T','U','F','H','C','C','S','S','S','Y','Y','E','Y','Y',
            'a','b','v','g','d','e','z','z','i','y','k','l','m','n','o','p',
            'r','s','t','u','f','h','c','c','s','s','s','y','y','e','y','y'
        };
        return translit[cp - 0x410];
    }
    if (cp == 0x401 || cp == 0x451) return 'E';
    return '?';
}

class SwitchDraw final : public Draw {
public:
    explicit SwitchDraw(SDL_Renderer* r) : renderer_(r) {}
    ~SwitchDraw() override {
        for (auto& item : textures_) SDL_DestroyTexture(item.second);
        for (auto& item : sounds_) Mix_FreeChunk(item.second);
    }
    void Rect(int x,int y,int w,int h,uint32_t rgba) override {
        color(rgba); SDL_Rect q{x,y,w,h}; SDL_RenderFillRect(renderer_, &q);
    }
    void Text(int x,int y,const char* s,uint32_t rgba,int scale=1) override {
        color(rgba); if (!s) return;
        const unsigned char* p = reinterpret_cast<const unsigned char*>(s);
        int ox=x;
        while (*p) {
            char ch = translitOne(p);
            if (ch >= 'a' && ch <= 'z') ch = char(ch - 'a' + 'A');
            const Glyph* g = nullptr;
            for (const auto& item : kFont) if (item.c == ch) { g=&item; break; }
            if (!g) g=&kFont[sizeof(kFont)/sizeof(kFont[0])-1];
            for (int row=0; row<7; ++row) for (int col=0; col<5; ++col)
                if (g->rows[row] & (1u << (4-col))) {
                    SDL_Rect px{ox+col*scale,y+row*scale,scale,scale};
                    SDL_RenderFillRect(renderer_, &px);
                }
            ox += 6*scale;
        }
    }
    void Image(const char* name,int x,int y) override {
        if (!name || !*name) return;
        SDL_Texture* texture = image(name);
        if (!texture) return;
        SDL_Rect dst{x,y,0,0};
        SDL_QueryTexture(texture,nullptr,nullptr,&dst.w,&dst.h);
        SDL_RenderCopy(renderer_,texture,nullptr,&dst);
    }
    void Fade(float a) override {
        if (a <= 0.f) return;
        SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer_,0,0,0,(Uint8)(std::min(1.f,a)*255));
        SDL_Rect q{0,0,320,240}; SDL_RenderFillRect(renderer_,&q);
        SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_NONE);
    }
    void Sound(const char* name) override {
        if (!name || !*name) return;
        Mix_Chunk* chunk = sound(name);
        if (chunk) Mix_PlayChannel(-1,chunk,0);
    }
private:
    static std::string assetPath(const char* name,const char* ext) {
        std::string path="romfs:/assets/"; path += name; path += ext; return path;
    }
    SDL_Texture* image(const char* name) {
        auto it=textures_.find(name); if (it!=textures_.end()) return it->second;
        std::string path=assetPath(name,".png");
        SDL_Surface* surface=IMG_Load(path.c_str()); if (!surface) return nullptr;
        SDL_Texture* texture=SDL_CreateTextureFromSurface(renderer_,surface);
        SDL_FreeSurface(surface); if (texture) textures_[name]=texture; return texture;
    }
    Mix_Chunk* sound(const char* name) {
        auto it=sounds_.find(name); if (it!=sounds_.end()) return it->second;
        std::string path=assetPath(name,".wav");
        Mix_Chunk* chunk=Mix_LoadWAV(path.c_str()); if (chunk) sounds_[name]=chunk; return chunk;
    }
    void color(uint32_t c) {
        SDL_SetRenderDrawColor(renderer_,(c>>24)&255,(c>>16)&255,(c>>8)&255,c&255);
    }
    SDL_Renderer* renderer_;
    std::map<std::string,SDL_Texture*> textures_;
    std::map<std::string,Mix_Chunk*> sounds_;
};

static Input readInput(SDL_GameController* pad) {
    Input in{}; if (!pad) return in;
    const Sint16 x=SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_LEFTX);
    const Sint16 y=SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_LEFTY);
    in.moveX=std::max(-1.f,std::min(1.f,x/32767.f));
    in.moveY=std::max(-1.f,std::min(1.f,-y/32767.f));
    in.up=SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_DPAD_UP)!=0;
    in.down=SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_DPAD_DOWN)!=0;
    in.confirm=SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_A)!=0;
    in.back=SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_B)!=0;
    in.jump=in.confirm;
    in.dash=SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_Y)!=0;
    in.shoot=SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_X)!=0;
    in.parry=SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_LEFTSHOULDER)!=0;
    return in;
}
}

int main(int, char**) {
    if (R_FAILED(romfsInit())) return 1;
    if (SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER|SDL_INIT_AUDIO)!=0) { romfsExit(); return 2; }
    IMG_Init(IMG_INIT_PNG); Mix_Init(0);
    const bool audioReady=(Mix_OpenAudio(44100,MIX_DEFAULT_FORMAT,2,1024)==0);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"0");
    SDL_Window* window=SDL_CreateWindow("UltraHRUSH",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,1280,720,SDL_WINDOW_SHOWN);
    if (!window) { if(audioReady) Mix_CloseAudio(); Mix_Quit(); IMG_Quit(); SDL_Quit(); romfsExit(); return 3; }
    SDL_Renderer* renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED);
    if (!renderer) renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);
    if (!renderer) { SDL_DestroyWindow(window); if(audioReady) Mix_CloseAudio(); Mix_Quit(); IMG_Quit(); SDL_Quit(); romfsExit(); return 4; }
    SDL_RenderSetLogicalSize(renderer,320,240);
    SDL_GameController* pad=nullptr;
    for (int i=0;i<SDL_NumJoysticks();++i) if (SDL_IsGameController(i)) { pad=SDL_GameControllerOpen(i); if(pad) break; }
    {
        SwitchDraw draw(renderer); App app; bool running=true; Uint32 previous=SDL_GetTicks();
        while (running) {
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type==SDL_QUIT) running=false;
                if (event.type==SDL_CONTROLLERDEVICEADDED && !pad && SDL_IsGameController(event.cdevice.which)) pad=SDL_GameControllerOpen(event.cdevice.which);
                if (event.type==SDL_CONTROLLERDEVICEREMOVED && pad && event.cdevice.which==SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(pad))) { SDL_GameControllerClose(pad); pad=nullptr; }
            }
            Uint32 now=SDL_GetTicks(); float dt=(now-previous)/1000.f; previous=now; dt=std::min(dt,0.05f);
            Input input=readInput(pad);
            SDL_SetRenderDrawColor(renderer,0,0,0,255); SDL_RenderClear(renderer);
            running=app.Frame(dt,input,draw); SDL_RenderPresent(renderer);
            Uint32 spent=SDL_GetTicks()-now; if (spent<16) SDL_Delay(16-spent);
        }
    }
    if (pad) SDL_GameControllerClose(pad);
    SDL_DestroyRenderer(renderer); SDL_DestroyWindow(window);
    if(audioReady) Mix_CloseAudio(); Mix_Quit(); IMG_Quit(); SDL_Quit(); romfsExit();
    return 0;
}
