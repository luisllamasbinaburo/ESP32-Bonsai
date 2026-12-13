// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "Canvas.h"
namespace world {
class Scene:public Canvas {
public:
    bool begin(int w,int h);
    void update(uint32_t dt);
    size_t memoryBytes() const { return sizeof(*this)+2*W*H; }
    void replant();
    void nextSeason() { season_=(season_+1)%4; }
    void togglePause() { paused_=!paused_; }
    uint32_t age() const { return age_; }
    int season() const { return season_; }
private:
    uint32_t age_=0,time_=0;
    int season_=0;
    bool paused_=false;
    void draw();
    void backdrop();
    void pot();
    void branch(int x,int y,int u,int v,int a,int b,float r,float end,float progress);
    void leaves(int x,int y,int radius,float progress,int seed);
};
}
