#pragma once
#include "preview.hpp"
#include <imgui.h>
#include <ImGuizmo.h>
namespace studio {
class Application {
 Platform &platform;Preview preview;Document document=Document::example();History history;
 std::set<Id>selected;Id primary=0;std::set<unsigned>components;
 int selectionMode=0,inspectorTab=0,operation=0;bool local=true,snap=false,playing=false,loop=true,dirty=false,showGrid=true,showWire=false,showPaths=true,layoutReset=false;
 float time=0,speed=1,snapSize=.25f,extrudeDistance=.25f,insetFactor=.2f,weldTolerance=.001f;
 float viewportX=0,viewportY=0,viewportW=640,viewportH=480;Mat4 view,projection;
 bool viewportHovered=false,quit=false,pendingDialog=false;int fileAction=0;unsigned textureSlot=0,materialIndex=0;
 bool allowDiscardOpen=false;std::filesystem::path pendingOpen;std::filesystem::path browserDirectory=std::filesystem::current_path();char filename[1024]{},pathInput[2048]{},filter[128]{};
 std::string status="Ready. Middle mouse: orbit; Shift+middle: pan; wheel: zoom.",savedJson;std::string pendingLabel;
 std::map<std::string,bool> testResults;std::filesystem::path settingsPath;
 uint64_t validatedRevision=0;std::string frameBefore;std::optional<Document> rollback;bool autoKey=false,exportSelection=false;
 void uvEditor();void menu();void hierarchy();void inspector();void modeling();void materials();void movement();void physics();void lighting();void scene();void timeline();void assets();void viewport();void dialogs();void shortcuts();
 void select(Id,bool extend=false);void add(int);void changed(const std::string &);void transaction(const std::string &,const std::function<void()> &);
 void editStart(const char*);void editFinish();void resetPreview();void newFile(bool example);void openDialog(int action);
 void performFile(const std::filesystem::path &);void keyframe();void remove();void duplicate();void undo(bool redo=false);
 std::vector<Id> ids()const{return {selected.begin(),selected.end()};}
 std::vector<unsigned> faceIds()const;std::vector<unsigned> vertexIds()const;
 std::optional<ImVec2> project(V3)const;Ray ray(ImVec2)const;
 void overlays();void manipulate();void componentPick(ImVec2,bool);void applyTransform(const Mat4 &,const Mat4 &);
public:
 Application(Platform &,const std::filesystem::path &project={});
 ~Application();
 void event(const SDL_Event &);void frame(float dt,bool validate=false);
 bool exiting()const{return quit;}void selfTest();void capture(const std::filesystem::path &,bool window=true);
 void exportTo(const std::filesystem::path &);void saveTo(const std::filesystem::path &);
 void setTime(float);void setQuality(int);void setComplexity(int);
 void report(const std::filesystem::path &)const;
};
}
