#include <ApplicationServices/ApplicationServices.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv){
  int W=argc>1?atoi(argv[1]):0,H=argc>2?atoi(argv[2]):0;
  CGDirectDisplayID ids[8];uint32_t n=0;CGGetOnlineDisplayList(8,ids,&n);
  for(uint32_t i=0;i<n;i++){
    CGDisplayModeRef cur=CGDisplayCopyDisplayMode(ids[i]);
    printf("display %u cur %zux%zu px %zux%zu %.0fHz\n",ids[i],CGDisplayModeGetWidth(cur),CGDisplayModeGetHeight(cur),CGDisplayModeGetPixelWidth(cur),CGDisplayModeGetPixelHeight(cur),CGDisplayModeGetRefreshRate(cur));
    CFStringRef k[]={kCGDisplayShowDuplicateLowResolutionModes};CFBooleanRef v[]={kCFBooleanTrue};
    CFDictionaryRef o=CFDictionaryCreate(NULL,(const void**)k,(const void**)v,1,NULL,NULL);
    CFArrayRef ms=CGDisplayCopyAllDisplayModes(ids[i],o);
    CGDisplayModeRef pick=NULL;
    for(CFIndex j=0;j<CFArrayGetCount(ms);j++){CGDisplayModeRef m=(CGDisplayModeRef)CFArrayGetValueAtIndex(ms,j);
      size_t pw=CGDisplayModeGetPixelWidth(m),ph=CGDisplayModeGetPixelHeight(m);double r=CGDisplayModeGetRefreshRate(m);
      if(!W)printf("  mode %zux%zu px %zux%zu %.0fHz\n",CGDisplayModeGetWidth(m),CGDisplayModeGetHeight(m),pw,ph,r);
      if(W&&pw==(size_t)W&&ph==(size_t)H&&CGDisplayModeGetWidth(m)==(size_t)(argc>3?atoi(argv[3]):W)&&(!pick||r>CGDisplayModeGetRefreshRate(pick)))pick=m;}
    if(pick){CGDisplayConfigRef c;CGBeginDisplayConfiguration(&c);CGConfigureDisplayWithDisplayMode(c,ids[i],pick,NULL);CGError e=CGCompleteDisplayConfiguration(c,kCGConfigureForSession);printf("set %dx%d -> err %d\n",W,H,e);}
  }
  return 0;}
