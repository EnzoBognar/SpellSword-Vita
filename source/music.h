/* Diagnostic PCM streaming. All shared state is protected by music_lock. */
#include <psp2/audioout.h>
#include <pthread.h>
#define MUSIC_FRAMES 1024
static pthread_mutex_t music_lock=PTHREAD_MUTEX_INITIALIZER;
static pthread_t music_thread;
static int music_started,music_quit,music_loop,music_active,music_error;
static unsigned music_blocks, music_loops;
static const char *music_tracks[]={"menu.mp3","bgm_a_fight.mp3","cave.mp3","dragons.mp3","magma.mp3"};
static unsigned music_track_index;
static FILE *music_file;
static int16_t music_buffers[2][MUSIC_FRAMES*2] __attribute__((aligned(64)));
static int music_attenuate=1;
static unsigned music_peak_in,music_peak_out,music_rail_samples;
static int music_volume_error;
#include "effects.h"
static void *music_worker(void *unused){
 (void)unused;
 int port=sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN,MUSIC_FRAMES,48000,SCE_AUDIO_OUT_MODE_STEREO);
 pthread_mutex_lock(&music_lock);music_error=port<0?port:0;pthread_mutex_unlock(&music_lock);
 if(port<0)return NULL;
 int volumes[2]={32768,32768};
 int vr=sceAudioOutSetVolume(port,SCE_AUDIO_VOLUME_FLAG_L_CH|SCE_AUDIO_VOLUME_FLAG_R_CH,volumes);
 pthread_mutex_lock(&music_lock);music_volume_error=vr;pthread_mutex_unlock(&music_lock);
 unsigned buffer_index=0;
 for(;;){
  pthread_mutex_lock(&music_lock);
  if(music_quit){pthread_mutex_unlock(&music_lock);break;}
  int active=music_active && music_file;
  int16_t *music_pcm=music_buffers[buffer_index];
  if(active){
   size_t n=fread(music_pcm,4,MUSIC_FRAMES,music_file);
   if(n<MUSIC_FRAMES && music_loop && !ferror(music_file)){rewind(music_file);music_loops++;n+=fread(music_pcm+n*2,4,MUSIC_FRAMES-n,music_file);}
   if(n<MUSIC_FRAMES){memset(music_pcm+n*2,0,(MUSIC_FRAMES-n)*4);music_active=0;}
   float gain=music_volume;if(!(gain>=0))gain=0;if(gain>1)gain=1;
   if(music_attenuate)gain*=0.39810717f;
   for(unsigned i=0;i<MUSIC_FRAMES*2;i++){
    int32_t input=music_pcm[i];unsigned peak=input<0?-input:input;
    if(peak>music_peak_in)music_peak_in=peak;
    if(input==32767 || input==-32768)music_rail_samples++;
    int32_t output=(int32_t)(input*gain);
    if(output>32767)output=32767;if(output<-32768)output=-32768;
    music_pcm[i]=(int16_t)output;peak=output<0?-output:output;
    if(peak>music_peak_out)music_peak_out=peak;
   }
  }
  if(!active)memset(music_pcm,0,MUSIC_FRAMES*4);
  active |= effect_mix(music_pcm);
  pthread_mutex_unlock(&music_lock);
  if(!active){sceKernelDelayThread(10000);continue;}
  int rc=sceAudioOutOutput(port,music_pcm);
  buffer_index^=1;
  pthread_mutex_lock(&music_lock);if(rc<0){music_error=rc;music_active=0;}else music_blocks++;pthread_mutex_unlock(&music_lock);
 }
 sceAudioOutReleasePort(port);return NULL;
}
static void music_ensure_worker(void){if(!music_started){int rc=pthread_create(&music_thread,NULL,music_worker,NULL);if(rc){report("PCM thread FAIL %d",rc);return;}music_started=1;}}
static void music_start(const char *key,int loop){
 const char *base=strrchr(key,'/');base=base?base+1:key;
 int valid=0;unsigned index=0;for(unsigned i=0;i<5;i++)if(!strcmp(base,music_tracks[i])){valid=1;index=i;}
 if(!valid){report("PCM unsupported track %s",key);return;}
 char path[256];snprintf(path,sizeof path,ROOT "audio-pcm/%s.pcm",base);
 FILE *f=fopen(path,"rb");if(!f){report("PCM open FAIL %s errno=%d",path,errno);return;}
 pthread_mutex_lock(&music_lock);if(music_file)fclose(music_file);music_file=f;music_track_index=index;music_loops=0;music_blocks=0;music_peak_in=music_peak_out=music_rail_samples=0;music_loop=loop;music_active=1;music_playing=music_loaded=1;pthread_mutex_unlock(&music_lock);
 if(!music_started){int rc=pthread_create(&music_thread,NULL,music_worker,NULL);if(rc){report("PCM thread FAIL %d",rc);pthread_mutex_lock(&music_lock);music_active=0;pthread_mutex_unlock(&music_lock);return;}music_started=1;}
 report("PCM start %s loop=%d buffer=%u bytes",path,loop,(unsigned)sizeof music_buffers);
}
static void music_test_next(void){
 pthread_mutex_lock(&music_lock);unsigned next=(music_track_index+1)%5;pthread_mutex_unlock(&music_lock);
 report("PCM diagnostic selection %u %s",next,music_tracks[next]);music_start(music_tracks[next],1);
}
static void music_command(int id,const void *args){
 pthread_mutex_lock(&music_lock);
 switch(id){case 4:case 5:music_active=0;break;case 14:case 15:music_active=music_file!=NULL;break;case 16:if(music_file)rewind(music_file);break;case 17:music_volume=audio_float(args);break;case 22:music_active=0;if(music_file)fclose(music_file);music_file=NULL;break;}
 music_playing=music_active;music_loaded=music_file!=NULL;
 pthread_mutex_unlock(&music_lock);
}
static void music_audit(void){
 pthread_mutex_lock(&music_lock);unsigned track=music_track_index,loops=music_loops,blocks=music_blocks,pi=music_peak_in,po=music_peak_out,rails=music_rail_samples;int err=music_error,active=music_active,mode=music_attenuate,vr=music_volume_error;music_peak_in=music_peak_out=music_rail_samples=0;pthread_mutex_unlock(&music_lock);
 report("PCM audit track=%s loops=%u blocks=%u error=%d active=%d buffer=%u attenuation=%d peak_in=%u peak_out=%u rail_samples=%u volume_rc=%d",music_tracks[track],loops,blocks,err,active,(unsigned)sizeof music_buffers,mode,pi,po,rails,vr);
}
static void music_shutdown(void){pthread_mutex_lock(&music_lock);music_quit=1;pthread_mutex_unlock(&music_lock);if(music_started)pthread_join(music_thread,NULL);if(music_file)fclose(music_file);music_file=NULL;music_audit();effect_audit();for(unsigned i=0;i<22;i++){free(effects[i].pcm);effects[i].pcm=NULL;}}
