// RAM reclaimed from the former 0x2600-byte ADC ring. Ring now ends at 0x20002441.
typedef struct {U time,delay; H speed,prior;} LinkEvent;
// Only one tile owns the network session. The PHY task resets its view on entry.
typedef struct {U chip,ctrl1,ctrl2,ctrl3,at,n,raw,ref,mv,cal; int now,lo,hi; U run,err;} Temp17;
typedef union {
 Temp17 temp;
 LinkEvent log[16];
 struct { H bins[60]; U at[9],sum[9]; } errors;
 U grid[14];
} LinkStore;
_Static_assert(sizeof(LinkStore)==192,"link workspace");
typedef struct {U time,ms; H high,low;} Dip;
typedef struct {
 U bt,firstTime,longest,shortest,lastDrop,rxDelta,when,dstart,psum,pcnt,started,elapsed,lastSample,repeatAt,nextDiag;
 H cached,bmax,bevents,phy,gig,bmsr,partner,local,ctrl,gctrl,eee,ours,prevRx,tdr;
 H fail[9],tests,failed,dips,restarts,minV,maxV,lastV;
 B fresh,bi,bn,wasLow,infoPage,kind,running,base[9],pattern,pause,lp,scroll,events,head,alert,target,mute,haveRx;
 B autoDiag,raw,sp,di,dh,pni,held,hasTime,ringIndex,history,firstValid,lastActive,ppi,beepLatch;
 H bat[64];
 LinkStore store;
 Dip sag[6];
 H dt[176],pre[120];
 U qstart,qtime,qtotal,qvalid,qclean,qbest,qpeak,qcross,qerr,qsignal,qdrops,qrx;
 H minute[60],history5[60];
 B qside,qprev,qreset,system,direct,retry; H thermAt;
 U bursts;
 B inBurst,scale,threshold,qmute,clipped;
 B ledLast,ledHold,ledOwner,ledFault,diagLed,ledResult,therm;
 U seed;
 H shape;
 B col,line,next,kind15,paused,lines,theme,step; H score,best;
 U botXp,botMeters,botAct;
 H botCables,botFaults,botDiags,botPoe,botLinks,botGigs,botScans,botShiftXp;
 B botBadges,botOff,botMood,botEnergy,botShift,botPage,botAnim,botEv;
 B botQc,botScan,botLink,botConfirm;
} Extra;
_Static_assert(sizeof(Extra)<=1532,"ring reserve");
_Static_assert(sizeof(State)==204,"layout");
#define QMODE (X.lp>=4)
#define X (*(volatile Extra*)0x20002444)
U ram_size(void){return sizeof(Extra);}
U gauge_mv(void){U v=F(0x7ba8)();X.cached=v;X.fresh=1;return v;}
static U checksum(U n){
 U x=0x5d;for(int j=0;j<20;j++){x=(x<<1)^(((x>>7)^(n>>j))&1?7:0);x&=255;}return x;
}
// 51 words as before. Legacy TX 015 line records are worth 100 points each.
// In new records the bottom 20 bits fit 50*21*6*3*3*16 combinations.
// New tags have a separate checksum mask from adjacent legacy score tags.
static const B tags[]={0,6,1,7,11,13};
static U mask16(U i){return i>=3?255:i==2?85:170;}
EXT void pack_settings(B *dst,B *src,U n){
 F(0x17b8)(dst,src,n);if(n!=200)return;
 U best=X.best,i=X.theme+3*(best>>8);
 U v=((((X.threshold*3+X.target)*6+S.alt)*21+S.zero)*50+(S.nvp?S.nvp-50:19))*16;
 v|=S.ru|(S.t568a<<1)|(X.mute<<2)|(X.qmute<<3);
 dst[165]=best^1;
 W(dst+200)=(tags[i]<<28)|((checksum(v)^dst[165]^mask16(i))<<20)|v;
}
// Companion profile lives in the same 2 KB settings page (0x0807f800..0x0807ffff)
// right after the 204-byte settings record, causing zero extra Flash page erases.
#define BOT_PAGE_ADDR 0x0807f900u
#define BOT_MAGIC 0x424f5431u
static EXT U bot_crc(const U *w,U n){
 U h=0x811c9dc5u;
 for(U i=0;i<n;i++){
  U v=w[i];
  for(U b=0;b<4;b++){h^=(v>>(8*b))&255u;h*=0x01000193u;}
 }
 return h^0xa55a3c96u;
}
static EXT void bot_load(void){
 U w[8];
 const volatile U *p=(const volatile U*)BOT_PAGE_ADDR;
 for(U i=0;i<8;i++)w[i]=p[i];
 if(!X.botEnergy)X.botEnergy=75;
 if(w[0]!=BOT_MAGIC||w[7]!=bot_crc(w,7))return;
 X.botXp=w[1];X.botMeters=w[2];
 X.botCables=w[3]&65535u;X.botFaults=w[3]>>16;
 X.botDiags=w[4]&65535u;X.botPoe=w[4]>>16;
 X.botLinks=w[5]&65535u;X.botGigs=w[5]>>16;
 X.botScans=w[6]&65535u;X.botBadges=(w[6]>>16)&255u;
 X.botOff=(w[6]>>24)&1u;
}
EXT void save_lock(void){
 U w[8];
 w[0]=BOT_MAGIC;
 w[1]=X.botXp;
 w[2]=X.botMeters;
 w[3]=((U)X.botCables)|((U)X.botFaults<<16);
 w[4]=((U)X.botDiags)|((U)X.botPoe<<16);
 w[5]=((U)X.botLinks)|((U)X.botGigs<<16);
 w[6]=((U)X.botScans)|((U)X.botBadges<<16)|((U)(X.botOff&1u)<<24);
 w[7]=bot_crc(w,7);
 for(U i=0;i<8;i++)F(0xc964)(BOT_PAGE_ADDR+4u*i,w[i]);
 F(0xc950)();
}
EXT void read_settings(B *dst,B *src,U n){
 F(0x17b8)(dst,src,n);if(n!=200)return;
 bot_load();
 U x=W(src+200),v=x&0xfffff,tag=x>>28,low=src[165],bad=checksum(v)^((x>>20)&255);
 dst[165]=1;
 for(U i=0;i<6;i++)if(tags[i]==tag){
  U best=(low^1)+((i>=3)<<8);
  if(bad!=(low^mask16(i))||best>504||v>=907200||!x)return;
  X.theme=i%3;X.best=best;X.mute=(v>>2)&1;X.qmute=(v>>3)&1;
  U q=v>>4;S.nvp=50+q%50;q/=50;S.zero=q%21;q/=21;S.alt=q%6;q/=6;
  X.target=q%3;X.threshold=q/3;
  goto common;
 }
 U best=0;
 if(tag==3||tag==5||tag==9){
  best=low;if(!best)return;
  tag=tag==5?12:tag==9?15:10;
 }
 if((tag!=10&&tag!=12&&tag!=15)||bad!=best||((v>>2)&63)>49||((v>>8)&31)>20||((v>>13)&7)>5||((v>>17)&3)>2)return;
 X.theme=0;X.best=best;S.nvp=50+((v>>2)&63);S.zero=(v>>8)&31;S.alt=(v>>13)&7;
 X.qmute=v>>19;X.threshold=tag==12?1:tag==15?2:0;
 X.mute=(v>>16)&1;X.target=(v>>17)&3;
common:
 S.ru=v&1;S.t568a=(v>>1)&1;S.known=100;
}
U tdr_status(U reg,H *p){U v=F(0xfe40)(reg,p);if(!(v&0x8000))X.tdr=v;return v;}
static void alarm(void){if(!X.mute)F(0x8998)(2);}
