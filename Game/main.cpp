#include "Engine/Core/Application.h"
#include <cstring>
int main(int argc,char** argv){int smoke=0;for(int i=1;i<argc;++i)if(std::strcmp(argv[i],"--smoke")==0)smoke=5;h2d::Application app;if(!app.Initialize())return 1;return app.Run(smoke);}
