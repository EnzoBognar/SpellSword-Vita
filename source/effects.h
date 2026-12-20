/* All playback state accessed under music_lock. */
static struct {int16_t *pcm; unsigned frames;} effects[22];
static struct {unsigned id; float pos,gain,pitch; int loop,paused;} voices[8];
static unsigned effect_replaced, effect_load_failed, effect_coalesced;
static unsigned effect_next=1,effect_bytes,effect_plays,effect_completed,effect_clipped,effect_rejected;
static int effect_load(unsigned id){
 if(id<1||id>21||id==15)return 0;
 if(effects[id].pcm)return 1;
 uint64_t ak5_load_start=ck_logs?sceKernelGetProcessTimeWide():0;
 char path[256];snprintf(path,sizeof path,ROOT "audio-pcm/%u.mp3.pcm",id);
 FILE *f=fopen(path,"rb");if(!f)return 0;
 if(fseek(f,0,SEEK_END)){fclose(f);return 0;}long n=ftell(f);
 if(n<=0||n%4||n>1024*1024||effect_bytes+(unsigned)n>4*1024*1024){fclose(f);return 0;}
 rewind(f);int16_t *buf=malloc(n);if(!buf){fclose(f);return 0;}
 if(fread(buf,1,n,f)!=(size_t)n){free(buf);fclose(f);return 0;}fclose(f);
 effects[id].pcm=buf;effects[id].frames=n/4;effect_bytes+=n;if(ak5_load_start)report("AK5 AUDIO COLD id=%u bytes=%ld us=%llu",id,n,(unsigned long long)(sceKernelGetProcessTimeWide()-ak5_load_start));return 1;
}
static int effect_play(unsigned id){
 if(!effect_load(id)){effect_load_failed++;return 0;}
 /* Coalesce identical attacks within 50 ms of playback. Keep distinct sounds. */
 for(unsigned j=0;j<8;j++){
  if(voices[j].id==id && !voices[j].paused && !voices[j].loop && voices[j].pos < 2400.0f*voices[j].pitch){effect_coalesced++;return 1;}
 }
 unsigned slot=8, victim=8; float shortest=0;
 for(unsigned j=0;j<8;j++){
  if(!voices[j].id){slot=j;break;}
  if(voices[j].loop || voices[j].paused)continue;
  float remaining=(effects[voices[j].id].frames-voices[j].pos)/voices[j].pitch;
  if(victim==8 || remaining<shortest){victim=j;shortest=remaining;}
 }
 if(slot==8){if(victim==8){effect_rejected++;return 0;}slot=victim;effect_replaced++;}
 voices[slot].id=id;voices[slot].pos=0;voices[slot].gain=1;voices[slot].pitch=1;voices[slot].loop=0;voices[slot].paused=0;effect_plays++;return 1;
}
static int effect_mix(int16_t *pcm){
 int active=0;float gain=effects_volume;if(!(gain>=0))gain=0;if(gain>1)gain=1;
 for(unsigned i=0;i<MUSIC_FRAMES;i++){
  int32_t l=pcm[i*2],r=pcm[i*2+1];
  for(unsigned j=0;j<8;j++){unsigned id=voices[j].id;if(!id||voices[j].paused)continue;active=1;unsigned pos=(unsigned)voices[j].pos;voices[j].pos+=voices[j].pitch;
   l+=(int32_t)(effects[id].pcm[pos*2]*gain*voices[j].gain*0.39810717f);r+=(int32_t)(effects[id].pcm[pos*2+1]*gain*voices[j].gain*0.39810717f);
   if(voices[j].pos>=effects[id].frames){if(voices[j].loop)voices[j].pos=0;else{voices[j].id=0;effect_completed++;}}
  }
  effect_clipped+=(l>32767||l<-32768)+(r>32767||r<-32768);
  pcm[i*2]=l>32767?32767:l<-32768?-32768:l;pcm[i*2+1]=r>32767?32767:r<-32768?-32768:r;
 }return active;
}
static void effect_test_next(void){pthread_mutex_lock(&music_lock);unsigned id=effect_next;int ok=effect_play(id);if(ok){effect_next++;if(effect_next==15)effect_next++;if(effect_next>21)effect_next=1;}pthread_mutex_unlock(&music_lock);report("EFFECT diagnostic id=%u result=%d",id,ok);}
static void effect_audit(void){pthread_mutex_lock(&music_lock);unsigned b=effect_bytes,p=effect_plays,c=effect_completed,cl=effect_clipped,r=effect_rejected,rep=effect_replaced,fail=effect_load_failed,co=effect_coalesced;pthread_mutex_unlock(&music_lock);report("EFFECT audit bytes=%u plays=%u completed=%u clipped=%u rejected=%u replaced=%u load_failed=%u coalesced=%u",b,p,c,cl,r,rep,fail,co);}
