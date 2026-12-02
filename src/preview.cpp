#include <studio/preview.hpp>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <fstream>
namespace studio {
using namespace vl;
void OrbitCamera::frame(const Document& document,std::span<const Id> ids) {
 const auto worlds=document.world();
 V3 lo{1e20f,1e20f,1e20f},hi{-1e20f,-1e20f,-1e20f};
 bool found=false;
 const auto included=[&](const Object& object){
  if(ids.empty())return true;
  for(const Object* node=&object;node;node=node->parent?document.find(node->parent):nullptr)
   if(std::find(ids.begin(),ids.end(),node->id)!=ids.end())return true;
  return false;
 };
 for(const auto& object:document.objects){
  if(object.kind!=Kind::Mesh||!active(document,object,0)||!included(object))continue;
  const auto [low,high]=bounds(geometry(object));
  for(unsigned i=0;i<8;i++){
   const auto p=rf::transformPoint(worlds.at(object.id),{i&1?high.x:low.x,i&2?high.y:low.y,i&4?high.z:low.z});
   lo={std::min(lo.x,p.x),std::min(lo.y,p.y),std::min(lo.z,p.z)};
   hi={std::max(hi.x,p.x),std::max(hi.y,p.y),std::max(hi.z,p.z)};
  }
  found=true;
 }
 if(found){
  target=(lo+hi)*.5f;
  distance=std::max(1.f,rf::length(hi-lo)*(document.projectInfo.contains("vehicle")?1.07f:.80f));
 }
}
Preview::Preview(Platform&p):platform(p){gl.load([&](const char*n){return p.resolve(n);});gl.GenFramebuffers(1,&fbo);gl.GenTextures(1,&color);resize(width,height);gfx::Context context{[&p](const char*n){return p.resolve(n);},[this]{return std::pair{width,height};},p.offscreen,[this]{return fbo;}};renderer=std::make_unique<gfx::Renderer>(context,gfx::GraphicsSettings::high());projectRenderer=std::make_unique<jsd::project::ProjectRenderer>(*renderer);settings();}
Preview::~Preview(){invalidate();for(auto &[key,t]:textures)renderer->destroyTexture(t);projectRenderer.reset();renderer.reset();gl.DeleteFramebuffers(1,&fbo);gl.DeleteTextures(1,&color);}
void Preview::resize(int w,int h){w=std::clamp(w,64,4096);h=std::clamp(h,64,4096);if(w==width&&h==height&&allocated)return;allocated=true;
 width=w;height=h;gl.BindTexture(GL_TEXTURE_2D,color);gl.TexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);gl.TexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);gl.TexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);gl.TexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);gl.TexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);gl.BindFramebuffer(GL_FRAMEBUFFER,fbo);gl.FramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,color,0);gl.DrawBuffer(GL_COLOR_ATTACHMENT0);if(gl.CheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE)throw std::runtime_error("Editor preview framebuffer is incomplete");gl.BindFramebuffer(GL_FRAMEBUFFER,0);if(renderer)renderer->resetHistory();}
void Preview::reloadTextures(){projectRenderer->reloadTextures();for(auto &[key,t]:textures)renderer->destroyTexture(t);textures.clear();warning.clear();}
void Preview::invalidate(){if(projectRenderer)projectRenderer->invalidate();styledQuality=-1;if(renderer)for(auto &[id,entry]:cache)for(auto [material,mesh]:entry.meshes)renderer->destroyMesh(mesh);cache.clear();cachedRevision=0;}
void Preview::settings(){auto s=gfx::graphicsPreset(gfx::GraphicsPreset(std::clamp(quality,0,4)));s.viewDistance=250;s.wireframe=style==2;s.gpuProfiling=true;renderer->setSettings(s);styledQuality=-1;}
gfx::Material Preview::material(const Surface&s){return projectRenderer->material(s);}
void Preview::render(const Document&d,float time,float delta,bool validate){
 if(styledQuality!=quality||styledRevision!=d.revision){auto s=gfx::graphicsPreset(gfx::GraphicsPreset(quality));s.viewDistance=250;s.wireframe=style==2;s.gpuProfiling=true;
 auto styleData=d.projectInfo.value("style",Json::object());
 #define STYLE(name) s.name=styleData.value(#name,s.name)
 STYLE(autoExposure);STYLE(bloomThreshold);STYLE(bloomStrength);STYLE(exposureCompensation);STYLE(fogDensity);STYLE(fogHeightFalloff);STYLE(motionBlurStrength);STYLE(vignette);STYLE(contrast);STYLE(saturation);STYLE(temporalWeight);STYLE(sharpening);
 #undef STYLE
 if(quality==3&&d.projectInfo.contains("highPreset")){auto h=d.projectInfo["highPreset"];s.viewDistance=h.value("viewDistance",s.viewDistance);
 #define Q(name) s.name=gfx::Quality(h.value(#name,int(s.name)))
 Q(terrainTessellation);Q(edgeFusion);Q(shadows);Q(bloom);Q(volumetricFog);Q(motionBlur);Q(depthOfField);Q(reflections);
 #undef Q
 }renderer->setSettings(s);styledQuality=quality;styledRevision=d.revision;}
 if(std::abs(simulation.time()-time)>.0001f||simulation.pose().empty()||cachedRevision!=d.revision){simulation.seek(d,time);cachedRevision=d.revision;}
 activeCamera=useSceneCamera?jsd::project::camera(d,time):orbit.camera();RenderOptions options;options.style=style;options.geometry=!terrainOnly;options.subdivisionCap=complexity==0?0:complexity==1?1:3;options.overlays=showOverlays;options.particles=showParticles&&!terrainOnly;options.audio=playAudio;
 gl.BindFramebuffer(GL_FRAMEBUFFER,fbo);projectRenderer->render(d,activeCamera,time,delta,simulation.pose(),options);warning=projectRenderer->warning();if(validate){renderer->check();renderer->validateFrame();}gl.BindFramebuffer(GL_FRAMEBUFFER,0);
}
void Preview::capture(const std::filesystem::path&p){gl.BindFramebuffer(GL_FRAMEBUFFER,fbo);if(p.extension()==".png"){gl.Finish();Image image{width,height,4,std::vector<unsigned char>(size_t(width)*height*4)};std::vector<unsigned char>pixels(image.rgba.size());gl.ReadPixels(0,0,width,height,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());for(int y=0;y<height;y++)std::copy_n(pixels.data()+size_t(height-1-y)*width*4,size_t(width)*4,image.rgba.data()+size_t(y)*width*4);writePng(image,p);}else renderer->screenshot(p);gl.BindFramebuffer(GL_FRAMEBUFFER,0);}
void Preview::captureWindow(const std::filesystem::path&p){platform.dimensions();std::vector<unsigned char>pixels(size_t(platform.width)*platform.height*4);gl.BindFramebuffer(GL_FRAMEBUFFER,0);gl.Finish();gl.ReadPixels(0,0,platform.width,platform.height,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());Image im{platform.width,platform.height,4,{}};im.rgba.resize(pixels.size());for(int y=0;y<im.height;y++)std::copy_n(pixels.data()+size_t(im.height-1-y)*im.width*4,size_t(im.width)*4,im.rgba.data()+size_t(y)*im.width*4);writePng(im,p);}
void Preview::beginUi(){platform.dimensions();gl.BindFramebuffer(GL_FRAMEBUFFER,0);gl.Viewport(0,0,platform.width,platform.height);gl.Disable(GL_SCISSOR_TEST);gl.ClearColor(.035f,.045f,.06f,1);gl.Clear(GL_COLOR_BUFFER_BIT);}
void Preview::endUi(){ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());}
}
