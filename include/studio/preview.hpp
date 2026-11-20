#pragma once
#include "simulation.hpp"
#include <frontier/detail/gl.hpp>
namespace studio {
struct OrbitCamera {
 V3 target{0,1,0};float yaw=.65f,pitch=.32f,distance=11,fov=50;
 gfx::Camera camera()const;
 void frame(const Document &,std::span<const Id> ids={});
};
class Preview {
 Platform &platform;vl::GL gl;unsigned fbo=0,color=0;int width=640,height=480;bool allocated=false;
 struct GpuObject{std::vector<std::pair<unsigned,gfx::MeshId>> meshes;};
 std::map<Id,GpuObject> cache;std::map<std::pair<std::string,bool>,gfx::TextureId> textures;
 uint64_t cachedRevision=0;int cachedCap=-1;
public:
 std::unique_ptr<gfx::Renderer> renderer;Simulation simulation;
 OrbitCamera orbit;gfx::Camera activeCamera;
 int quality=3,complexity=2,style=0;float resolution=1;bool grid=true,useSceneCamera=false;
 explicit Preview(Platform &);~Preview();
 unsigned texture()const{return color;}int renderWidth()const{return width;}int renderHeight()const{return height;}
 std::string warning;void reloadTextures();
 void resize(int,int);void settings();void invalidate();
 void render(const Document &,float time,float delta,bool validate=false);
 void capture(const std::filesystem::path &);void captureWindow(const std::filesystem::path &);
 void beginUi();void endUi();
 gfx::Material material(const Surface &);
 const std::map<Id,Mat4>&world()const{return simulation.pose();}
};
}
