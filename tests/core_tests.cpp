#include <studio/document.hpp>
#include <studio/simulation.hpp>
#include <studio/preferences.hpp>
#include <studio/navigation.hpp>
#include <iostream>
int main(){using namespace studio;int count=0;auto check=[&](bool ok,const char*name){if(!ok)throw std::runtime_error(name);++count;std::cout<<"PASS "<<name<<'\n';};try{
 auto d=Document::example();d.validate();auto j=d.json();auto copy=Document::fromJson(j);check(copy.json()==j,"project model roundtrip");
 for(int i=0;i<7;i++){auto m=primitive(i);validate(m);check(!triangles(m).empty(),"all editable primitives triangulate");}
 {
  const gfx::Vertex a{{0,0,0},{0,0,1},{.2f,.4f,.6f,1},0,0};
  const gfx::Vertex b{{1,0,0},{0,0,1},{},1,0};
  const gfx::Vertex c{{0,1,0},{0,0,1},{},0,1};
  auto seam=a;seam.u=.5f;seam.n={0,1,0};
  const std::array input{a,b,c,seam,b,c,a,a,a};
  auto model=fromRenderTriangles(input);
  validate(model);
  const auto output=triangles(model).at(0);
  check(model.vertices.size()==4&&model.faces.size()==2&&output.size()==6,
       "render triangles deduplicate vertices and ignore degenerate triangles");
  check(output[0].c.b==.6f&&output[3].u==.5f&&output[3].n.y==1,
       "authored colours, normals and UV seams survive mesh conversion");
  Document vehicle;vehicle.materials.push_back(Surface{});
  const auto assembly=vehicle.add(Kind::Empty,"Engine");
  const auto part=vehicle.add(Kind::Mesh,"Engine cover",std::move(model));
  vehicle.find(part)->parent=assembly;
  const Ray ray{{.25f,.25f,1},{0,0,-1}};
  check(pick(vehicle,vehicle.world(),ray)->object==part,"pick a native triangle mesh");
  vehicle.find(assembly)->visible=false;
  check(!pick(vehicle,vehicle.world(),ray),"picking ignores hidden assemblies");
  vehicle.find(assembly)->visible=true;
  vehicle.find(assembly)->components["visibility"]=Json::array({{1.f,false}});
  check(!pick(vehicle,vehicle.world(),ray,2.f),"picking uses preview visibility time");
 }
 auto box=primitive(0);auto before=box.faces.size();std::vector<unsigned>face{4};extrude(box,face,.5f);validate(box);check(box.faces.size()==before+4,"region extrusion produces side walls");inset(box,face,.2f);validate(box);check(box.faces.size()>10,"inset creates face ring");subdivide(box);validate(box);check(!triangles(box).empty(),"conforming subdivision remains renderable");mirror(box,0);validate(box);weld(box);validate(box);check(!box.faces.empty(),"mirror and weld preserve valid topology");projectUV(box,3);validate(box);check(!triangles(box).empty(),"box UV seams retain renderable geometry");
 Mesh concave;for(auto p:std::vector<V3>{{0,0,0},{2,0,0},{2,2,0},{1,1,0},{0,2,0}})concave.vertices.push_back({p});concave.faces={{{0,1,2,3,4},0}};check(triangulate(concave,concave.faces[0]).size()==3,"concave polygon ear clipping");
 auto id=d.objects[0].id;auto child=d.add(Kind::Empty,"Child");d.find(child)->transform.position={2,3,4};auto w=d.world().at(child);d.reparent(child,id);check(rf::distance(rf::transformPoint(d.world().at(child),{}),rf::transformPoint(w,{}))<1e-4f,"reparent preserves world pose");bool rejected=false;try{d.reparent(id,child);}catch(...){rejected=true;}check(rejected,"parent cycles rejected");
 History history;history.begin(d,"Move");d.find(id)->transform.position.x=8;history.commit(d);check(history.undo(d)&&d.find(id)->transform.position.x!=8,"undo restores authored transform");check(history.redo(d)&&d.find(id)->transform.position.x==8,"redo restores edit");
 auto temp=std::filesystem::temp_directory_path()/("jsd-editor-test-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));std::filesystem::create_directories(temp);
 Image image{2,2,4,std::vector<unsigned char>(16,180)};writePng(image,temp/"texture.png");auto loaded=loadImage(temp/"texture.png");check(loaded.rgba==image.rgba,"PNG writer is decoded losslessly by engine");d.materials[0].albedo=(temp/"texture.png").string();d.save(temp/"Scene with spaces.jsdscene");auto saved=Document::load(temp/"Scene with spaces.jsdscene");check(saved.objects.size()==d.objects.size()&&std::filesystem::exists(saved.materials[0].albedo),"project asset bundling and spaces");
 for(auto extension:{".obj",".gltf",".glb"}){auto file=temp/(std::string("roundtrip")+extension);exportModel(d,file);Document target;target.materials.push_back(Surface{});auto result=importModel(target,file,temp/"cache");check(!result.ids.empty(),"OBJ / glTF / GLB export and import");target.validate();}
 Document physics;physics.materials.push_back(Surface{});Id ground=physics.add(Kind::Mesh,"Floor",primitive(0));physics.find(ground)->transform.scale={10,1,10};physics.find(ground)->transform.position.y=-.5;physics.find(ground)->physics.mode=1;Id body=physics.add(Kind::Mesh,"Body",primitive(0));physics.find(body)->transform.position.y=3;physics.find(body)->physics.mode=3;
 Simulation simulation;simulation.enabled=true;auto authored=physics.json();simulation.seek(physics,2);check(rf::transformPoint(simulation.pose().at(body),{}).y>.48&&rf::transformPoint(simulation.pose().at(body),{}).y<.55,"engine dynamic preview rests on collider");check(physics.json()==authored,"preview leaves authored project untouched");simulation.bake(physics,std::vector<Id>{body},1,30);check(physics.find(body)->motion.keys.size()==31,"physics baking generates timeline keys");

 auto testDoc=d;testDoc.materials[0].emissive={.8f,.4f,.1f,1};testDoc.materials[0].emission=5;testDoc.materials[0].clearcoat=.7f;exportModel(testDoc,temp/"emission.glb");Document imported;imported.materials.push_back(Surface{});importModel(imported,temp/"emission.glb",temp/"cache");check(std::abs(imported.materials[1].emissive.r*imported.materials[1].emission-4)<.001f,"glTF HDR emissive strength roundtrip");check(std::abs(imported.materials[1].clearcoat-.7f)<.001f,"glTF clearcoat roundtrip");
 auto snapshot=imported.json();bool badImport=false;atomicWrite(temp/"bad.obj","v 0 0 0\nf 1 2 999\n");try{importModel(imported,temp/"bad.obj",temp);}catch(...){badImport=true;}check(badImport&&imported.json()==snapshot,"malformed model import is atomic");
 auto selected=std::vector<Id>{d.objects[0].id};exportModel(d,temp/"selected.glb",selected);Document selectedDoc;selectedDoc.materials.push_back(Surface{});auto only=importModel(selectedDoc,temp/"selected.glb",temp/"cache");check(only.ids.size()==1,"selected-only export excludes the rest of the scene");
 for(float yaw:{-125.f,20.f,145.f}){Transform t{{2,3,4},{25,yaw,-40},{2,3,4}};auto m=matrix(t),back=matrix(decompose(m));float error=0;for(int i=0;i<16;i++)error+=std::abs(m.m[i]-back.m[i]);check(error<.001f,"TRS matrix decomposition roundtrip");}
 Preferences preferences;preferences.uiScale=1.5f;preferences.panSensitivity=2;preferences.save(temp/"preferences.json");auto restoredPreferences=Preferences::load(temp/"preferences.json");check(restoredPreferences.uiScale==1.5f&&restoredPreferences.panSensitivity==2,"UI and navigation preferences persist independently of project files");
 auto invalidPreferences=preferences.json();invalidPreferences["uiScale"]=20;invalidPreferences["panSensitivity"]=-2;auto boundedPreferences=Preferences::fromJson(invalidPreferences);check(boundedPreferences.uiScale==2&&boundedPreferences.panSensitivity==.1f,"preferences values have safe bounds");
 invalidPreferences["uiScale"]="large";bool badPreferences=false;try{Preferences::fromJson(invalidPreferences);}catch(...){badPreferences=true;}check(badPreferences,"malformed preferences rejected");
 auto futurePreferences=preferences.json();futurePreferences["version"]=2;badPreferences=false;try{Preferences::fromJson(futurePreferences);}catch(...){badPreferences=true;}check(badPreferences,"unsupported preferences version rejected");
 OrbitCamera orbit;auto oldCamera=orbit.camera();auto oldTarget=orbit.target;float oldDistance=orbit.distance;orbit.pan(100,-60,600);auto movedCamera=orbit.camera();auto shift=orbit.target-oldTarget;check(rf::length(shift)>.1f&&rf::distance(movedCamera.position-oldCamera.position,shift)<.0001f,"mouse pan translates camera and target together");check(rf::distance(movedCamera.direction,oldCamera.direction)<.0001f&&orbit.distance==oldDistance,"pan preserves view direction and focus distance");
 OrbitCamera large;large.distance*=2;large.pan(100,-60,600);check(rf::distance(large.target-oldTarget,shift*2)<.0001f,"camera pan scales with depth and projection");
 OrbitCamera dense;dense.pan(200,-120,1200);check(rf::distance(dense.target-oldTarget,shift)<.0001f,"camera pan is consistent across viewport resolutions");
 auto unchanged=orbit.target;orbit.pan(100,100,0);check(rf::distance(unchanged,orbit.target)==0,"invalid viewport does not move camera");
 gfx::Camera sceneCamera{{10,20,30},rf::normalized(V3{1,-.2f,2}),65,.03f,{}};OrbitCamera freeCamera;freeCamera.adopt(sceneCamera);check(rf::distance(freeCamera.camera().position,sceneCamera.position)<.0001f&&rf::distance(freeCamera.camera().direction,sceneCamera.direction)<.0001f&&freeCamera.fov==65,"free navigation adopts scene camera without changing its pose");
 std::filesystem::remove_all(temp);std::cout<<count<<" editor checks passed\n";return 0;
 }catch(const std::exception&e){std::cerr<<"FAILED "<<e.what()<<'\n';return 1;}}
