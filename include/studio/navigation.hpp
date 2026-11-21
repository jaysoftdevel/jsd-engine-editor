#pragma once
#include "document.hpp"
namespace studio {
struct OrbitCamera {
 V3 target{0,1,0};float yaw=.65f,pitch=.32f,distance=11,fov=50;
 gfx::Camera camera()const{V3 p=target+V3{std::sin(yaw)*std::cos(pitch),std::sin(pitch),-std::cos(yaw)*std::cos(pitch)}*distance;return {p,rf::normalized(target-p),fov,.03f,{}};}
 void frame(const Document &,std::span<const Id> ids={});
 void pan(float dx,float dy,float viewportHeight,float sensitivity=1){
  if(!std::isfinite(dx)||!std::isfinite(dy)||!std::isfinite(viewportHeight)||viewportHeight<=0||!std::isfinite(sensitivity))return;
  auto forward=camera().direction;V3 right=rf::normalized(rf::cross(forward,{0,1,0})),up=rf::normalized(rf::cross(right,forward));
  float metresPerPixel=2*distance*std::tan(fov*rf::pi/360)/viewportHeight;
  target+=right*(-dx*metresPerPixel*sensitivity)+up*(dy*metresPerPixel*sensitivity);
 }
 void rotate(float dx,float dy){yaw-=dx*.006f;pitch=std::clamp(pitch+dy*.006f,-1.5f,1.5f);}
 void zoom(float wheel){distance=std::clamp(distance*std::exp(-wheel*.14f),.15f,1000.f);}
 void adopt(const gfx::Camera&c){
  auto dir=rf::normalized(c.direction);yaw=std::atan2(-dir.x,dir.z);pitch=std::clamp(std::asin(std::clamp(-dir.y,-1.f,1.f)),-1.5f,1.5f);
  fov=c.optics?c.optics->verticalFovDegrees():c.fovDegrees;
  V3 offset{std::sin(yaw)*std::cos(pitch),std::sin(pitch),-std::cos(yaw)*std::cos(pitch)};
  target=c.position-offset*distance;
 }
};
}
