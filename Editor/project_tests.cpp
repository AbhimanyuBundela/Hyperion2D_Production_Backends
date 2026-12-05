#include "ProjectData.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
int main(){namespace fs=std::filesystem;using namespace h2d::editor;auto dir=fs::temp_directory_path()/"hyperion2d_editor_project_test";fs::remove_all(dir);Project p;std::string e;assert(p.Create(dir,"Sample",e));auto& x=p.AddEntity();x.name="Hero";x.x=32;x.rigidbody=true;x.collider=true;x.player=true;x.bodyType=BodyType::Dynamic;x.moveSpeed=315;assert(p.Save(e));Project q;assert(q.Open(dir,e));assert(q.entities.size()==1 && q.entities[0].name=="Hero" && q.entities[0].x==32 && q.entities[0].rigidbody && q.entities[0].collider && q.entities[0].player && q.entities[0].bodyType==BodyType::Dynamic && q.entities[0].moveSpeed==315);auto bmp=dir.parent_path()/"h2d_asset_test.bmp";{std::ofstream f(bmp,std::ios::binary);f<<"BMP";}assert(q.Import(bmp,e));Project r;assert(r.Open(dir,e));assert(r.assets.size()==1);fs::remove(bmp);fs::remove_all(dir);std::cout<<"Editor project save/open/import test passed\n";}
