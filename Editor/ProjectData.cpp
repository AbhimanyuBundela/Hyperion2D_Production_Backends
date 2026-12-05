#include "ProjectData.h"
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cctype>
namespace fs=std::filesystem;
namespace h2d::editor {
static bool fail(std::string& e,const std::string& m){e=m;return false;}
static bool safeName(const std::string& s){return !s.empty() && s.size()<100 && s.find_first_of("/\\:*?\"<>|")==std::string::npos && s!="." && s!="..";}
bool Project::Create(const fs::path& folder,const std::string& projectName,std::string& e){
 if(!safeName(projectName))return fail(e,"Invalid project name");
 std::error_code ec;auto p=fs::absolute(folder,ec);if(ec)return fail(e,ec.message());
 if(fs::exists(p/"Project.h2d"))return fail(e,"Project already exists in this directory");
 fs::create_directories(p/"Assets",ec);if(ec)return fail(e,ec.message());
 root=p;name=projectName;assets.clear();entities.clear();nextId=1;return Save(e);
}
bool Project::Open(const fs::path& folder,std::string& e){
 std::error_code ec;auto p=fs::absolute(folder,ec);if(ec)return fail(e,ec.message());
 std::ifstream f(p/"Project.h2d");if(!f)return fail(e,"Project.h2d not found");
 std::string magic,n;std::uint64_t next=1;size_t ac=0,ecount=0;
 if(!(f>>magic) || (magic!="H2D_PROJECT_1" && magic!="H2D_PROJECT_2") || !(f>>std::quoted(n)>>next>>ac) || ac>100000)return fail(e,"Invalid project file");
 std::vector<Asset> aa;for(size_t i=0;i<ac;++i){Asset a;if(!(f>>a.id>>std::quoted(a.relativePath)))return fail(e,"Invalid asset record");fs::path r(a.relativePath);if(r.is_absolute() || a.relativePath.find("..")!=std::string::npos)return fail(e,"Unsafe asset path");aa.push_back(a);}
 if(!(f>>ecount) || ecount>100000)return fail(e,"Invalid entity count");
 std::vector<Entity> ee;for(size_t i=0;i<ecount;++i){Entity x;if(!(f>>x.id>>std::quoted(x.name)>>x.textureId>>x.x>>x.y>>x.w>>x.h>>x.angle))return fail(e,"Invalid entity record");if(magic=="H2D_PROJECT_2"){
 int sprite,cam,rb,col,player,body,sensor;
 if(!(f>>sprite>>cam>>rb>>col>>player>>body>>x.gravityScale>>x.linearDamping>>x.friction>>x.restitution>>sensor>>x.moveSpeed>>x.jumpImpulse))return fail(e,"Invalid v2 component record");
 if(body<0||body>2)return fail(e,"Invalid physics body type");
 x.sprite=sprite!=0;x.camera=cam!=0;x.rigidbody=rb!=0;x.collider=col!=0;x.player=player!=0;x.bodyType=static_cast<BodyType>(body);x.sensor=sensor!=0;
 }ee.push_back(x);}
 root=p;name=n;nextId=next;assets=std::move(aa);entities=std::move(ee);return true;
}
bool Project::Save(std::string& e)const{
 if(!Ready())return fail(e,"No project open");
 auto target=root/"Project.h2d";auto temp=root/"Project.h2d.tmp";std::ofstream f(temp,std::ios::trunc);
 if(!f)return fail(e,"Cannot write project file");
 f<<"H2D_PROJECT_2\n"<<std::quoted(name)<<' '<<nextId<<'\n'<<assets.size()<<'\n';
 for(auto& a:assets)f<<a.id<<' '<<std::quoted(a.relativePath)<<'\n';
 f<<entities.size()<<'\n';for(auto& x:entities)f<<x.id<<' '<<std::quoted(x.name)<<' '<<x.textureId<<' '<<x.x<<' '<<x.y<<' '<<x.w<<' '<<x.h<<' '<<x.angle<<' '<<int(x.sprite)<<' '<<int(x.camera)<<' '<<int(x.rigidbody)<<' '<<int(x.collider)<<' '<<int(x.player)<<' '<<int(x.bodyType)<<' '<<x.gravityScale<<' '<<x.linearDamping<<' '<<x.friction<<' '<<x.restitution<<' '<<int(x.sensor)<<' '<<x.moveSpeed<<' '<<x.jumpImpulse<<'\n';
 f.flush();if(!f)return fail(e,"Write failed");f.close();
 std::error_code ec;fs::rename(temp,target,ec);if(ec){fs::remove(target,ec);ec.clear();fs::rename(temp,target,ec);}if(ec)return fail(e,ec.message());return true;
}
bool Project::Import(const fs::path& source,std::string& e){
 if(!Ready())return fail(e,"Create or open a project first");
 std::error_code ec;if(!fs::is_regular_file(source,ec))return fail(e,"Source file does not exist");
 std::string ext=source.extension().string();std::transform(ext.begin(),ext.end(),ext.begin(),[](unsigned char c){return char(std::tolower(c));});
 if(ext!=".bmp" && ext!=".png" && ext!=".jpg" && ext!=".jpeg")return fail(e,"Supported textures: BMP, PNG, JPG");
 auto dest=root/"Assets"/source.filename();if(fs::equivalent(source,dest,ec) && !ec)return fail(e,"Asset already imported");
 ec.clear();if(fs::exists(dest,ec))return fail(e,"Filename already exists in Assets");
 fs::copy_file(source,dest,fs::copy_options::none,ec);if(ec)return fail(e,ec.message());
 assets.push_back({nextId++, (fs::path("Assets")/source.filename()).generic_string()});return Save(e);
}
Entity& Project::AddEntity(){Entity x;x.id=nextId++;x.name="Entity "+std::to_string(x.id);entities.push_back(x);return entities.back();}
const Asset* Project::FindAsset(std::uint64_t id)const{for(auto& a:assets)if(a.id==id)return &a;return nullptr;}
}
