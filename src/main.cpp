#include <studio/application.hpp>
#include <jsd/engine.hpp>
#include <jsd/filesystem.hpp>
#include <imgui_impl_opengl3.h>
#include <chrono>
#include <iostream>
#include <fstream>
#include <thread>
using namespace studio;
static int studioMain(int argc,char**argv){try{
 if(argc==2&&std::string_view(argv[1])=="--version"){std::cout<<"JSD Studio "<<JSD_STUDIO_VERSION<<" | JSD Game Engine "<<jsd_game_engine_version()<<'\n';return 0;}
 bool offscreen=false,validate=false,selfTest=false,terrainView=false,preferencesOpen=false,uiScaleSet=false;float uiScale=0;std::filesystem::path preferencesFile;int frames=0,width=1600,height=1000,quality=3,complexity=2;float time=0;std::filesystem::path project,capture,report,exportPath,savePath,saveAfterPath,actionsPath;
 auto value=[&](int&i){if(++i>=argc)throw std::runtime_error("Missing command-line value");return std::string(argv[i]);};
 for(int i=1;i<argc;i++){std::string a=argv[i];if(a=="--preferences")preferencesOpen=true;else if(a=="--preferences-file")preferencesFile=jsd::utf8_path(value(i));else if(a=="--ui-scale"){uiScale=std::stof(value(i));uiScaleSet=true;}else if(a=="--terrain")terrainView=true;else if(a=="--offscreen")offscreen=true;else if(a=="--validate")validate=true;else if(a=="--self-test")selfTest=true;else if(a=="--frames")frames=std::stoi(value(i));else if(a=="--width")width=std::stoi(value(i));else if(a=="--height")height=std::stoi(value(i));else if(a=="--project")project=jsd::utf8_path(value(i));else if(a=="--capture")capture=jsd::utf8_path(value(i));else if(a=="--actions")actionsPath=jsd::utf8_path(value(i));else if(a=="--report")report=jsd::utf8_path(value(i));else if(a=="--export")exportPath=jsd::utf8_path(value(i));else if(a=="--save-after")saveAfterPath=jsd::utf8_path(value(i));else if(a=="--save")savePath=jsd::utf8_path(value(i));else if(a=="--time")time=std::stof(value(i));else if(a=="--quality"){gfx::GraphicsPreset p;if(!gfx::parseGraphicsPreset(value(i),p))throw std::runtime_error("Unknown preview quality");quality=int(p);}else if(a=="--complexity")complexity=std::stoi(value(i));else if(a=="--help"){std::cout<<"JSD Studio native 3D editor\n--project file.jsdproject --quality minimal|low|medium|high|max\n--offscreen --frames N --width N --height N --capture editor.png\n--export model.glb --save scene.jsdproject --time S --complexity 0|1|2\n--validate --self-test --report results.json\n--preferences --ui-scale 0.75..2 --preferences-file preferences.json\n";return 0;}else throw std::runtime_error("Unknown option: "+a);}
 if((uiScaleSet&&(!std::isfinite(uiScale)||uiScale<.75f||uiScale>2))||width<1024||height<700||width>4096||height>4096||frames<0||time<0||!std::isfinite(time)||complexity<0||complexity>2)throw std::runtime_error("Invalid editor dimensions/time/options");if(offscreen&&frames==0)frames=1;
 Json actions=Json::array();if(!actionsPath.empty()){std::ifstream f(actionsPath);f>>actions;if(!actions.is_array()||actions.size()>10000)throw std::runtime_error("Invalid input action list");}
 Platform platform(offscreen,width,height);platform.setVSync(true);IMGUI_CHECKVERSION();ImGui::CreateContext();ImGui::GetIO().Fonts->AddFontDefault();ImGui::GetIO().DisplaySize={float(width),float(height)};
 if(!ImGui_ImplOpenGL3_Init("#version 330"))throw std::runtime_error("Cannot initialize editor UI renderer");
 {Application app(platform,project,preferencesFile);if(uiScaleSet)app.setUiScale(uiScale);if(preferencesOpen)app.showPreferences();app.setTerrainWorkspace(terrainView);app.setQuality(quality);app.setComplexity(complexity);if(selfTest)app.selfTest();app.setTime(time);
  if(!savePath.empty())app.saveTo(savePath);if(!exportPath.empty())app.exportTo(exportPath);
  vl::GL gl;gl.load([&](const char*n){return platform.resolve(n);});auto previous=std::chrono::steady_clock::now();int frame=0;
  while(!app.exiting()&&(!frames||frame<frames)){
   for(const auto &a:actions)if(a.at("frame").get<int>()==frame){SDL_Event event{};std::string type=a.at("type");if(type=="key"){event.type=a.value("down",true)?vl::sdl::keyDown:vl::sdl::keyUp;event.key.keysym.scancode=a.at("scan");event.key.keysym.mod=a.value("mod",0);}else if(type=="move"){event.type=vl::sdl::mouseMotion;event.motion.x=a.at("x");event.motion.y=a.at("y");}else if(type=="button"){event.type=a.value("down",true)?vl::sdl::mouseDown:vl::sdl::mouseUp;event.button.button=a.value("button",1);}else if(type=="text"){event.type=vl::sdl::textInput;auto s=a.at("text").get<std::string>();std::snprintf(event.text.text,sizeof event.text.text,"%s",s.c_str());}else if(type=="wheel"){event.type=vl::sdl::mouseWheel;event.wheel.y=a.at("y");}else throw std::runtime_error("Unsupported input action");app.event(event);}
   SDL_Event e{};if(platform.window)while(SDL_PollEvent(&e))app.event(e);platform.dimensions();int w=platform.width,h=platform.height;if(platform.window)SDL_GetWindowSize(platform.window,&w,&h);auto&io=ImGui::GetIO();io.DisplaySize={float(w),float(h)};io.DisplayFramebufferScale={float(platform.width)/w,float(platform.height)/h};auto now=std::chrono::steady_clock::now();float dt=offscreen?1.f/60:std::clamp(std::chrono::duration<float>(now-previous).count(),.001f,.25f);previous=now;io.DeltaTime=dt;
   app.prepareFrame();ImGui_ImplOpenGL3_NewFrame();ImGui::NewFrame();ImGuizmo::BeginFrame();app.frame(dt,validate);ImGui::Render();
   // The engine viewport is an FBO texture; UI compositing uses the same GL context.
   gl.BindFramebuffer(vl::GL_FRAMEBUFFER,0);gl.Viewport(0,0,platform.width,platform.height);gl.Disable(vl::GL_SCISSOR_TEST);gl.ClearColor(.03f,.04f,.055f,1);gl.Clear(vl::GL_COLOR_BUFFER_BIT);ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
   ++frame;if(frames&&frame==frames&&!capture.empty())app.capture(capture);platform.present();
  }
  if(!saveAfterPath.empty())app.saveTo(saveAfterPath);if(!report.empty())app.report(report);std::cout<<"JSD Studio: "<<frame<<" frames completed\n";
 }
 ImGui_ImplOpenGL3_Shutdown();ImGui::DestroyContext();return 0;
 }catch(const std::exception&e){std::cerr<<"JSD Studio: "<<e.what()<<'\n';return 1;}}

#ifdef _WIN32
int wmain(int argc, wchar_t** argv) {
    std::vector<std::string> arguments;
    arguments.reserve(argc);
    for (int i=0;i<argc;++i)arguments.push_back(jsd::path_utf8(std::filesystem::path(argv[i])));
    std::vector<char*> pointers;
    pointers.reserve(arguments.size()+1);
    for (auto& arg:arguments)pointers.push_back(arg.data());
    pointers.push_back(nullptr);
    return studioMain(argc,pointers.data());
}
#else
int main(int argc,char** argv) {
    return studioMain(argc,argv);
}
#endif
