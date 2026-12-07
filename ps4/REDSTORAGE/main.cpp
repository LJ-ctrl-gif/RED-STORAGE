#include <SDL2/SDL.h>
#include <sys/statvfs.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const int W=1920, H=1080;
static SDL_Window* window=nullptr;
static SDL_Renderer* renderer=nullptr;
static int page=0, focus=0;
static bool editing=false;
static int editField=0;
static char numberBuffer[32]={0};
static int keyFocus=0;
static double profileTotal=1.0, profileFree=0.5;
static bool profileSet=false;
static double gameSizeGb=0.0;
static uint64_t diskTotal=0, diskFree=0;
static char sourcePath[64]="NOT VERIFIED";
static bool diskValid=false;

static void color(Uint8 r, Uint8 g, Uint8 b){ SDL_SetRenderDrawColor(renderer,r,g,b,255); }
static void rect(int x,int y,int w,int h,Uint8 r,Uint8 g,Uint8 b){
  SDL_Rect a={x,y,w,h}; color(r,g,b); SDL_RenderFillRect(renderer,&a);
}
static const uint8_t* glyph(char c){
  static const uint8_t blank[7]={0,0,0,0,0,0,0};
  static const uint8_t font[42][7]={
    {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},
    {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
    {14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},
    {7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17},{17,25,25,21,19,19,17},{14,17,17,17,17,17,14},
    {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
    {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
    {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
    {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
    {14,17,17,15,1,1,14},{0,4,4,0,4,4,0},{0,0,0,31,0,0,0},
    {0,0,14,0,14,0,0},{0,0,0,0,0,4,8},{0,0,0,0,0,0,0}
  };
  if(c>='A'&&c<='Z') return font[c-'A'];
  if(c>='0'&&c<='9') return font[26+c-'0'];
  if(c==':') return font[36];
  if(c=='-') return font[37];
  if(c=='.') return font[38];
  if(c=='/') return font[39];
  if(c=='%') return font[40];
  return blank;
}
static void text(int x,int y,const char* s,int scale,Uint8 r,Uint8 g,Uint8 b){
  color(r,g,b);
  for(;*s;s++,x+=6*scale){
    const uint8_t* bits=glyph(*s);
    for(int row=0;row<7;row++) for(int col=0;col<5;col++)
      if(bits[row]&(1<<(4-col))) rect(x+col*scale,y+row*scale,scale,scale,r,g,b);
  }
}
static void refreshStorage(){
  const char* paths[]={"/user","/data","/"};
  diskValid=false;
  for(unsigned i=0;i<3;i++){
    struct statvfs v;
    if(statvfs(paths[i],&v)==0 && v.f_blocks>0 && v.f_frsize>0){
      diskTotal=(uint64_t)v.f_blocks*(uint64_t)v.f_frsize;
      diskFree=(uint64_t)v.f_bavail*(uint64_t)v.f_frsize;
      strncpy(sourcePath,paths[i],sizeof(sourcePath)-1);
      sourcePath[sizeof(sourcePath)-1]=0;
      diskValid=true;
      return;
    }
  }
}
static void header(const char* subtitle){
  rect(0,0,W,H,5,5,7);
  rect(0,0,W,10,225,20,45);
  text(84,58,"RED STORAGE",5,245,245,248);
  text(86,112,subtitle,2,160,165,175);
  rect(80,165,1760,2,70,20,28);
  text(84,1000,"CROSS SELECT  CIRCLE BACK  L1 R1 SWITCH PAGE",2,130,130,140);
  text(1640,1000,"PS4 BUILD 0.1",2,225,35,55);
}
static void card(int x,int y,int w,int h,const char* title,bool selected){
  rect(x,y,w,h,selected?55:25,selected?13:25,selected?22:30);
  rect(x,y,w,4,selected?245:90,selected?30:30,selected?55:40);
  text(x+28,y+25,title,2,selected?255:190,selected?230:195,selected?235:205);
}
static void dashboard(){
  header("CONSOLE STORAGE OVERVIEW");
  card(80,210,850,270,"ACTUAL FILESYSTEM",focus==0);
  card(970,210,870,270,"AVAILABLE SPACE",focus==1);
  if(diskValid){
    char a[64],b[64]; snprintf(a,sizeof(a),"TOTAL %.3f TB",(double)diskTotal/1e12);
    snprintf(b,sizeof(b),"FREE  %.3f TB",(double)diskFree/1e12);
    text(120,310,a,4,245,245,245); text(1010,310,b,4,245,245,245);
    text(120,405,"SOURCE PATH",2,150,155,165); text(320,405,sourcePath,2,245,55,75);
  }else text(120,315,"STORAGE SOURCE NOT FOUND",4,245,55,75);
  card(80,520,850,360,"PROFILE CAPACITY",focus==2);
  card(970,520,870,360,"GAME SIZE CALCULATOR",focus==3);
  if(profileSet){
    char a[64],b[64]; snprintf(a,sizeof(a),"TOTAL %.3f TB",profileTotal); snprintf(b,sizeof(b),"FREE %.3f TB",profileFree);
    text(120,625,a,4,245,245,245); text(120,715,b,4,245,245,245);
  }else text(120,650,"NOT CONFIGURED",4,150,155,165);
  text(1010,650,"ESTIMATE GAMES THAT FIT",3,245,245,245);
  text(1010,720,"EDIT PROFILE TO SET CAPACITY",2,150,155,165);
  text(100,920,"NOTE: MEASURED MOUNT IS A CANDIDATE. VERIFY AGAINST PS4 SETTINGS.",2,245,80,90);
}
static void profile(){
  header("APP ONLY PROFILE EDITOR - DOES NOT CHANGE PS4 SETTINGS");
  if(editing){
    text(120,220,editField==0?"EDIT TOTAL CAPACITY TB":"EDIT FREE SPACE TB",4,245,245,245);
    text(120,300,numberBuffer[0]?numberBuffer:"0",5,245,55,75);
    const char* labels[14]={"1","2","3","4","5","6","7","8","9","0",".","DEL","CANCEL","DONE"};
    for(int i=0;i<14;i++){
      int col=i%4,row=i/4,x=120+col*250,y=390+row*135;
      bool selected=(i==keyFocus);
      rect(x,y,220,100,selected?75:25,selected?12:25,selected?28:32);
      rect(x,y,220,4,selected?255:85,selected?35:35,selected?65:45);
      text(x+28,y+38,labels[i],3,selected?255:205,selected?235:210,selected?235:215);
    }
    text(120,960,"D PAD MOVE   CROSS SELECT   CIRCLE CANCEL",2,150,155,165);
    return;
  }
  card(80,230,1760,190,"CUSTOM TOTAL CAPACITY TB",focus==0);
  card(80,470,1760,190,"CUSTOM FREE SPACE TB",focus==1);
  char a[64],b[64]; snprintf(a,sizeof(a),"%.3f TB",profileTotal); snprintf(b,sizeof(b),"%.3f TB",profileFree);
  text(130,320,a,5,245,245,245); text(130,560,b,5,245,245,245);
  card(80,730,1760,130,"EDIT SELECTED VALUE",focus==2);
  text(120,775,"CROSS EDIT  UP DOWN CHANGE FIELD  CIRCLE BACK",2,245,55,75);
  text(120,900,"VALUES ARE SESSION ONLY UNTIL A VERIFIED SAVE LOCATION IS IMPLEMENTED",2,150,155,165);
}
static void calculator(){
  header("GAME SIZE ESTIMATOR - ESTIMATE ONLY");
  card(80,210,1760,190,"AVAILABLE SPACE SOURCE",focus==0);
  double freeGb=diskValid?(double)diskFree/1e9:(profileSet?profileFree*1000.0:0.0);
  char available[80];
  if(diskValid) snprintf(available,sizeof(available),"MEASURED CANDIDATE %.2f GB",freeGb);
  else if(profileSet) snprintf(available,sizeof(available),"PROFILE VALUE %.2f GB",freeGb);
  else snprintf(available,sizeof(available),"NO VERIFIED OR PROFILE VALUE");
  text(130,290,available,3,diskValid?245:190,diskValid?245:190,diskValid?245:190);
  card(80,440,1760,190,"GAME SIZE INPUT - GB",focus==1);
  char sizeText[80];
  if(gameSizeGb>0.0) snprintf(sizeText,sizeof(sizeText),"%.2f GB PER GAME",gameSizeGb);
  else snprintf(sizeText,sizeof(sizeText),"NOT SET - SELECT AND ENTER SIZE");
  text(130,520,sizeText,4,245,55,75);
  card(80,670,1760,190,"ESTIMATED NUMBER OF GAMES",focus==2);
  if(gameSizeGb>0.0 && freeGb>0.0){
    char result[80]; snprintf(result,sizeof(result),"%llu GAMES FIT",(unsigned long long)(freeGb/gameSizeGb));
    text(130,750,result,5,245,245,245);
  }else text(130,750,"ENTER GAME SIZE TO CALCULATE",3,150,155,165);
  text(100,920,"CROSS EDIT INPUT  L1 R1 SWITCH PAGE  ESTIMATE DOES NOT INSTALL GAMES",2,245,80,90);
}
static void about(){
  header("ABOUT RED STORAGE");
  card(80,240,1760,550,"READ ONLY STORAGE DASHBOARD",focus==0);
  text(130,340,"BLACK UI / NEON RED ACCENTS",4,245,245,245);
  text(130,440,"NO FILE DELETION OR SYSTEM PARTITION MODIFICATION",3,245,55,75);
  text(130,530,"PROFILE VALUES ARE SEPARATE FROM REAL STORAGE",3,245,245,245);
  text(130,620,"MOUNT DETECTION MUST BE VERIFIED ON TARGET FIRMWARE",3,245,245,245);
}
static void render(){
  if(page==0) dashboard(); else if(page==1) profile(); else if(page==2) calculator(); else about();
  SDL_RenderPresent(renderer);
  SDL_UpdateWindowSurface(window);
}
static void changePage(int d){ page=(page+d+4)%4; focus=0; editing=false; }
static void moveKeypad(int dx,int dy){
  int row=keyFocus/4, col=keyFocus%4;
  row+=dy; col+=dx;
  if(row<0) row=0; if(row>3) row=3;
  if(col<0) col=0; if(col>3) col=3;
  if(row==3 && col>1) col=1;
  keyFocus=row*4+col;
}
static void handleButton(int b){
  if(editing){
    if(b==1){ editing=false; return; }
    if(b==13) moveKeypad(0,-1);
    if(b==14) moveKeypad(0,1);
    if(b==15) moveKeypad(-1,0);
    if(b==16) moveKeypad(1,0);
    if(b==0){
      const char* labels[14]={"1","2","3","4","5","6","7","8","9","0",".","DEL","CANCEL","DONE"};
      if(keyFocus==12){ editing=false; return; }
      if(keyFocus==13){
        double v=atof(numberBuffer);
        if(numberBuffer[0] && v>=0){
          if(editField==0 && v>=profileFree){ profileTotal=v; profileSet=true; }
          else if(editField==1 && v<=profileTotal){ profileFree=v; profileSet=true; }
          else if(editField==2 && v>0.0){ gameSizeGb=v; }
        }
        editing=false; return;
      }
      size_t n=strlen(numberBuffer);
      if(keyFocus==11){ if(n>0) numberBuffer[n-1]=0; }
      else if(keyFocus==10){ if(!strchr(numberBuffer,'.') && n<28){ numberBuffer[n]='.'; numberBuffer[n+1]=0; } }
      else if(n<28){ numberBuffer[n]=labels[keyFocus][0]; numberBuffer[n+1]=0; }
    }
    return;
  }
  if(b==9){ changePage(1); return; }
  if(b==0){ if(page==0 && focus==0) refreshStorage(); else if(page==1 && focus<2){ editField=focus; numberBuffer[0]=0; keyFocus=0; editing=true;} else if(page==2 && focus==1){ editField=2; numberBuffer[0]=0; keyFocus=0; editing=true;} else if(page==2 && focus==0) refreshStorage(); return; }
  if(b==1){ if(page!=0) changePage(-1); return; }
  if(b==13){ focus=(focus+3)%4; return; }
  if(b==14){ focus=(focus+1)%4; return; }
  if(b==4) changePage(-1);
  if(b==5) changePage(1);
}
int main(int argc,char** argv){
  (void)argc;(void)argv;
  if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_JOYSTICK|SDL_INIT_EVENTS)!=0) return 1;
  window=SDL_CreateWindow("RED STORAGE",SDL_WINDOWPOS_UNDEFINED,SDL_WINDOWPOS_UNDEFINED,W,H,0);
  if(!window) return 2;
  SDL_Surface* surface=SDL_GetWindowSurface(window);
  renderer=SDL_CreateSoftwareRenderer(surface);
  if(!renderer) return 3;
  if(SDL_NumJoysticks()>0) SDL_JoystickOpen(0);
  refreshStorage();
  bool running=true;
  while(running){
    SDL_Event e;
    while(SDL_PollEvent(&e)){
      if(e.type==SDL_QUIT) running=false;
      else if(e.type==SDL_JOYBUTTONDOWN) handleButton(e.jbutton.button);
      else if(e.type==SDL_KEYDOWN){
        SDL_Keycode k=e.key.keysym.sym;
        if(editing){
          if(k==SDLK_ESCAPE) editing=false;
          else if(k==SDLK_LEFT) moveKeypad(-1,0);
          else if(k==SDLK_RIGHT) moveKeypad(1,0);
          else if(k==SDLK_UP) moveKeypad(0,-1);
          else if(k==SDLK_DOWN) moveKeypad(0,1);
          else if(k==SDLK_RETURN) handleButton(0);
        }else if(k==SDLK_LEFT) changePage(-1);
        else if(k==SDLK_RIGHT) changePage(1);
        else if(k==SDLK_UP) focus=(focus+3)%4;
        else if(k==SDLK_DOWN) focus=(focus+1)%4;
        else if(k==SDLK_RETURN && page==0 && focus==0) refreshStorage();
        else if(k==SDLK_ESCAPE) running=false;
      }
    }
    render();
    SDL_Delay(16);
  }
  SDL_Quit();
  return 0;
}
