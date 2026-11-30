#define BLAZE_IMPLEMENTATION
#include "blaze.h"
#include "snappy.h"
#include <chrono>
#include <cstdio>
#include <vector>
#include <string>
#include <cstring>
using namespace std::chrono;
static double now(){return duration<double,std::milli>(steady_clock::now().time_since_epoch()).count();}
template<class F> double best(F f){double b=1e18,t0=now();int n=0;while(n<5||(now()-t0<300&&n<2000)){double a=now();f();double d=now()-a;if(d<b)b=d;n++;}return b;}
int main(int c,char**v){printf("[");for(int i=1;i<c;i++){FILE*f=fopen(v[i],"rb");std::vector<uint8_t> d;uint8_t buf[65536];size_t k;while((k=fread(buf,1,sizeof buf,f))>0)d.insert(d.end(),buf,buf+k);fclose(f);
std::vector<uint8_t> q(blaze_bound(d.size())),o(d.size()+16);size_t qn=0;
double be=best([&]{qn=blaze_compress(d.data(),d.size(),q.data());});
double bd=best([&]{blaze_decompress(q.data(),qn,o.data(),o.size());});
bool qok=memcmp(o.data(),d.data(),d.size())==0;
std::string s;double se=best([&]{s.clear();snappy::Compress((const char*)d.data(),d.size(),&s);});
std::string r;double sd=best([&]{r.clear();snappy::Uncompress(s.data(),s.size(),&r);});
bool sok=r.size()==d.size()&&memcmp(r.data(),d.data(),d.size())==0;
const char*nm=strrchr(v[i],'/');printf("%s{\"file\":\"%s\",\"in\":%zu,\"blaze\":%zu,\"be\":%.5f,\"bd\":%.5f,\"snappy\":%zu,\"se\":%.5f,\"sd\":%.5f,\"ok\":%s}",i>1?",":"",nm?nm+1:v[i],d.size(),qn,be,bd,s.size(),se,sd,qok&&sok?"true":"false");}
printf("]\n");}
