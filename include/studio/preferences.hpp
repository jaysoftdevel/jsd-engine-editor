#pragma once
#include "document.hpp"
#include <fstream>
namespace studio {
struct Preferences {
 float uiScale=1,panSensitivity=1;
 static float bounded(float value,float fallback,float lo,float hi){return std::isfinite(value)?std::clamp(value,lo,hi):fallback;}
 void normalize(){uiScale=bounded(uiScale,1,.75f,2);panSensitivity=bounded(panSensitivity,1,.1f,4);}
 Json json()const{auto p=*this;p.normalize();return {{"format","jsd-editor-preferences"},{"version",1},{"uiScale",p.uiScale},{"panSensitivity",p.panSensitivity}};}
 static Preferences fromJson(const Json&j){
  if(!j.is_object()||j.value("format",std::string{})!="jsd-editor-preferences"||!j.contains("version")||!j["version"].is_number_integer()||j["version"].get<int>()!=1)throw std::runtime_error("Unsupported editor preferences file");
  Preferences p;
  auto number=[&](const char*key,float fallback){if(!j.contains(key))return fallback;if(!j[key].is_number())throw std::runtime_error(std::string("Invalid preference: ")+key);return j[key].get<float>();};
  p.uiScale=number("uiScale",1);p.panSensitivity=number("panSensitivity",1);p.normalize();return p;
 }
 static Preferences load(const std::filesystem::path&path){std::ifstream in(path);if(!in)throw std::runtime_error("Cannot read editor preferences");Json j;in>>j;return fromJson(j);}
 void save(const std::filesystem::path&path)const{atomicWrite(path,json().dump(2)+"\n");}
};
}
