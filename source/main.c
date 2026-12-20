#include <strings.h>
#include <setjmp.h>
typedef enum { _URC_NO_REASON=0, _URC_END_OF_STACK=5 } _Unwind_Reason_Code;
struct _Unwind_Context;
extern _Unwind_Reason_Code _Unwind_Backtrace(_Unwind_Reason_Code (*)(struct _Unwind_Context *,void *),void *);
#include <vitasdk.h>
#include <psp2/touch.h>
#include <psp2/power.h>
#include <psp2/ime_dialog.h>
static int aa_touch_mode,aa_intro_done,aa_intro_seen=-100;
#include <kubridge.h>
#include <vitaGL.h>
#include <stdio.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <zlib.h>
#include <limits.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <dirent.h>
#include <stddef.h>
#include "so_util.h"
#define ROOT "ux0:data/spellsword/"
static FILE *logfile;
static int aj_diagnostic, aj_booting=1, aj_menu_logged;
static uint64_t aj_start;
static char aj_log_buffer[262144];
static int ak4_cpu_before, ak4_cpu_changed;
static int ck_logs=0;
static void ck_load_logs(void){ck_logs=0;}
static void ck_toggle_logs(void){ck_logs=!ck_logs;if(logfile){if(ck_logs)fputs("\nSpellSword Build dev01l7 port 0.9.0 - logging resumed\n",logfile);fflush(logfile);}}
static uint32_t *fb;
static so_module mod;
/* AK6: immutable after first title; zero disables assembly fast path. */
uintptr_t ak6_dispatch_classes[8];
static unsigned ak6_deaths,ak6_explosions,ak6_deadfx,ak6_gems,ak6_poison,ak6_parts;
static int ak6_counting;
static uint64_t ak7_us[28],ak7_max[28];
static unsigned ak7_n[28];
static int ak7_active;
static int ak153_enabled=1;
static uint64_t ak153_us[36],ak153_max[36],ak153_self[36],ak153_child[64];
static unsigned ak153_n[36],ak153_depth;

static void report(const char *fmt, ...) {
 if (!logfile) return;
 va_list ap; va_start(ap,fmt); vfprintf(logfile,fmt,ap); va_end(ap); fputc('\n',logfile); if(aj_diagnostic) fflush(logfile);
}
#define report(...) do { if(ck_logs) report(__VA_ARGS__); } while(0)
/* AK151: aggregate menu-frame timings; no timers on gameplay frames. */
static int ak151_active;
static SceUID ak151_thread=-1;
static uint64_t ak151_us[10],ak151_max[10],ak151_bytes[10],ak151_image_start[3];
static unsigned ak151_n[10],ak151_classes;
static uint64_t ak151_begin(void){return ak151_active && sceKernelGetThreadId()==ak151_thread?sceKernelGetProcessTimeWide():0;}
static uint64_t ak153_begin(void){if(!ak153_enabled || ak153_depth>=64)return 0;uint64_t t=ak151_begin();if(t)ak153_child[ak153_depth++]=0;return t;}
static void ak153_end(unsigned id,uint64_t t){if(!t)return;int e=errno;uint64_t d=sceKernelGetProcessTimeWide()-t;uint64_t child=ak153_child[--ak153_depth];if(ak153_depth)ak153_child[ak153_depth-1]+=d;ak153_n[id]++;ak153_us[id]+=d;ak153_self[id]+=d>child?d-child:0;if(d>ak153_max[id])ak153_max[id]=d;errno=e;}
static void ak153_reset(void){memset(ak153_us,0,sizeof ak153_us);memset(ak153_max,0,sizeof ak153_max);memset(ak153_self,0,sizeof ak153_self);memset(ak153_n,0,sizeof ak153_n);ak153_depth=0;}
static void ak153_dump(unsigned frame){
 if(ak153_n[7])report("AK153 NATIVE frame=%u name=spritefile n=%u us=%llu self=%llu max=%llu",frame,ak153_n[7],(unsigned long long)ak153_us[7],(unsigned long long)ak153_self[7],(unsigned long long)ak153_max[7]);
 if(ak153_n[8])report("AK153 NATIVE frame=%u name=texture n=%u us=%llu self=%llu max=%llu",frame,ak153_n[8],(unsigned long long)ak153_us[8],(unsigned long long)ak153_self[8],(unsigned long long)ak153_max[8]);
 if(ak153_n[12])report("AK153 NATIVE frame=%u name=addchild n=%u us=%llu self=%llu max=%llu",frame,ak153_n[12],(unsigned long long)ak153_us[12],(unsigned long long)ak153_self[12],(unsigned long long)ak153_max[12]);
 if(ak153_n[17])report("AK153 NATIVE frame=%u name=spritetexture n=%u us=%llu self=%llu max=%llu",frame,ak153_n[17],(unsigned long long)ak153_us[17],(unsigned long long)ak153_self[17],(unsigned long long)ak153_max[17]);
 if(ak153_n[22])report("AK153 NATIVE frame=%u name=removechild n=%u us=%llu self=%llu max=%llu",frame,ak153_n[22],(unsigned long long)ak153_us[22],(unsigned long long)ak153_self[22],(unsigned long long)ak153_max[22]);
 if(ak153_n[23])report("AK153 NATIVE frame=%u name=detachchild n=%u us=%llu self=%llu max=%llu",frame,ak153_n[23],(unsigned long long)ak153_us[23],(unsigned long long)ak153_self[23],(unsigned long long)ak153_max[23]);
 if(ak153_n[24])report("AK153 NATIVE frame=%u name=cleanup n=%u us=%llu self=%llu max=%llu",frame,ak153_n[24],(unsigned long long)ak153_us[24],(unsigned long long)ak153_self[24],(unsigned long long)ak153_max[24]);
 if(ak153_n[25])report("AK153 NATIVE frame=%u name=nodedealloc n=%u us=%llu self=%llu max=%llu",frame,ak153_n[25],(unsigned long long)ak153_us[25],(unsigned long long)ak153_self[25],(unsigned long long)ak153_max[25]);
 if(ak153_n[28])report("AK153 NATIVE frame=%u name=hatcell n=%u us=%llu self=%llu max=%llu",frame,ak153_n[28],(unsigned long long)ak153_us[28],(unsigned long long)ak153_self[28],(unsigned long long)ak153_max[28]);
 if(ak153_n[29])report("AK153 NATIVE frame=%u name=amuletcell n=%u us=%llu self=%llu max=%llu",frame,ak153_n[29],(unsigned long long)ak153_us[29],(unsigned long long)ak153_self[29],(unsigned long long)ak153_max[29]);
 if(ak153_n[30])report("AK153 NATIVE frame=%u name=ringcell n=%u us=%llu self=%llu max=%llu",frame,ak153_n[30],(unsigned long long)ak153_us[30],(unsigned long long)ak153_self[30],(unsigned long long)ak153_max[30]);
 if(ak153_n[31])report("AK153 NATIVE frame=%u name=achievementrow n=%u us=%llu self=%llu max=%llu",frame,ak153_n[31],(unsigned long long)ak153_us[31],(unsigned long long)ak153_self[31],(unsigned long long)ak153_max[31]);
 if(ak153_n[32])report("AK153 NATIVE frame=%u name=achievements n=%u us=%llu self=%llu max=%llu",frame,ak153_n[32],(unsigned long long)ak153_us[32],(unsigned long long)ak153_self[32],(unsigned long long)ak153_max[32]);
 if(ak153_n[33])report("AK153 NATIVE frame=%u name=missions n=%u us=%llu self=%llu max=%llu",frame,ak153_n[33],(unsigned long long)ak153_us[33],(unsigned long long)ak153_self[33],(unsigned long long)ak153_max[33]);
 if(ak153_n[34])report("AK153 NATIVE frame=%u name=amulettab n=%u us=%llu self=%llu max=%llu",frame,ak153_n[34],(unsigned long long)ak153_us[34],(unsigned long long)ak153_self[34],(unsigned long long)ak153_max[34]);
 if(ak153_n[35])report("AK153 NATIVE frame=%u name=ringtab n=%u us=%llu self=%llu max=%llu",frame,ak153_n[35],(unsigned long long)ak153_us[35],(unsigned long long)ak153_self[35],(unsigned long long)ak153_max[35]);
}
static void ak151_end(unsigned k,uint64_t t,uint64_t bytes){if(!t)return;int e=errno;uint64_t d=sceKernelGetProcessTimeWide()-t;ak151_n[k]++;ak151_us[k]+=d;ak151_bytes[k]+=bytes;if(d>ak151_max[k])ak151_max[k]=d;errno=e;}
static void ak151_reset(int active){ak151_active=active;memset(ak151_us,0,sizeof ak151_us);memset(ak151_max,0,sizeof ak151_max);memset(ak151_bytes,0,sizeof ak151_bytes);memset(ak151_n,0,sizeof ak151_n);memset(ak151_image_start,0,sizeof ak151_image_start);ak151_classes=0;}
static void ak151_dump(unsigned frame){static const char *names[]={"fopen","fread","fseek","fclose","open","read","image_data","image_file","image_decode","delay"};for(unsigned k=0;k<10;k++)if(ak151_n[k])report("AK151 COST frame=%u name=%s n=%u us=%llu max=%llu bytes=%llu",frame,names[k],ak151_n[k],(unsigned long long)ak151_us[k],(unsigned long long)ak151_max[k],(unsigned long long)ak151_bytes[k]);report("AK151 CLASSES frame=%u n=%u",frame,ak151_classes);}
static void aj_stage(const char *name){
 report("AJ BOOT %s ms=%llu",name,(unsigned long long)((sceKernelGetProcessTimeWide()-aj_start)/1000));
 if(logfile)fflush(logfile);
}
static void color(uint32_t c) { if(fb) for(int i=0;i<960*544;i++) fb[i]=c; }
static int mapped(uintptr_t p) {
 if(p>=mod.text_base && p-mod.text_base<=mod.text_size-4) return 1;
 for(int i=0;i<mod.n_data;i++) if(p>=mod.data_base[i] && p-mod.data_base[i]<=mod.data_size[i]-4) return 1;
 return 0;
}

static __attribute__((pcs("aapcs"),noinline)) double ss_sqrt(double a) { return sqrt(a); }
static __attribute__((pcs("aapcs"),noinline)) float ss_sqrtf(float a) { return sqrtf(a); }
static __attribute__((pcs("aapcs"),noinline)) double ss_floor(double a) { return floor(a); }
static __attribute__((pcs("aapcs"),noinline)) float ss_floorf(float a) { return floorf(a); }
static __attribute__((pcs("aapcs"),noinline)) double ss_ceil(double a) { return ceil(a); }
static __attribute__((pcs("aapcs"),noinline)) float ss_ceilf(float a) { return ceilf(a); }
static __attribute__((pcs("aapcs"),noinline)) double ss_sin(double a) { return sin(a); }
static __attribute__((pcs("aapcs"),noinline)) float ss_sinf(float a) { return sinf(a); }
static __attribute__((pcs("aapcs"),noinline)) double ss_cos(double a) { return cos(a); }
static __attribute__((pcs("aapcs"),noinline)) float ss_cosf(float a) { return cosf(a); }
static __attribute__((pcs("aapcs"),noinline)) float ss_tanf(float a) { return tanf(a); }
static __attribute__((pcs("aapcs"),noinline)) float ss_acosf(float a) { return acosf(a); }
static __attribute__((pcs("aapcs"),noinline)) float ss_asinf(float a) { return asinf(a); }
static __attribute__((pcs("aapcs"),noinline)) float ss_atan2f(float a, float b) { return atan2f(a, b); }
static __attribute__((pcs("aapcs"),noinline)) double ss_pow(double a, double b) { return pow(a, b); }
static __attribute__((pcs("aapcs"),noinline)) float ss_powf(float a, float b) { return powf(a, b); }
static __attribute__((pcs("aapcs"),noinline)) float ss_expf(float a) { return expf(a); }
static __attribute__((pcs("aapcs"),noinline)) double ss_log(double a) { return log(a); }
static __attribute__((pcs("aapcs"),noinline)) float ss_logf(float a) { return logf(a); }
static __attribute__((pcs("aapcs"),noinline)) double ss_fmod(double a, double b) { return fmod(a, b); }
static __attribute__((pcs("aapcs"),noinline)) float ss_fmodf(float a, float b) { return fmodf(a, b); }
static __attribute__((pcs("aapcs"),noinline)) float ss_fmaxf(float a, float b) { return fmaxf(a, b); }
static __attribute__((pcs("aapcs"),noinline)) double ss_round(double a) { return round(a); }
static __attribute__((pcs("aapcs"),noinline)) float ss_roundf(float a) { return roundf(a); }
static __attribute__((pcs("aapcs"),noinline)) float ss_fadd(float a, float b) { return a + b; }
static __attribute__((pcs("aapcs"),noinline)) int64_t ss_f2lz(float a) { return (int64_t)a; }
static __attribute__((pcs("aapcs"),noinline)) float ss_fdiv(float a, float b) { return a / b; }
static __attribute__((pcs("aapcs"),noinline)) int ss_fcmpge(float a, float b) { return a >= b; }
static __attribute__((pcs("aapcs"),noinline)) float ss_l2f(int64_t a) { return (float)a; }
static __attribute__((pcs("aapcs"),noinline)) uint64_t ss_f2ulz(float a) { return (uint64_t)a; }
static __attribute__((pcs("aapcs"),noinline)) int ss_dcmpun(double a, double b) { return isnan(a) || isnan(b); }
static __attribute__((pcs("aapcs"),noinline)) int ss_dcmpgt(double a, double b) { return a > b; }
static __attribute__((pcs("aapcs"),noinline)) float ss_ul2f(uint64_t a) { return (float)a; }
static __attribute__((pcs("aapcs"),noinline)) int ss_dcmpeq(double a, double b) { return a == b; }
static __attribute__((pcs("aapcs"),noinline)) unsigned ss_uidiv(unsigned a, unsigned b) { return a / b; }
static __attribute__((pcs("aapcs"),noinline)) double ss_ui2d(unsigned a) { return (double)a; }
static __attribute__((pcs("aapcs"),noinline)) int ss_dcmple(double a, double b) { return a <= b; }
static __attribute__((pcs("aapcs"),noinline)) int ss_fcmplt(float a, float b) { return a < b; }
static __attribute__((pcs("aapcs"),noinline)) uint64_t ss_d2ulz(double a) { return (uint64_t)a; }
static __attribute__((pcs("aapcs"),noinline)) double ss_i2d(int a) { return (double)a; }
extern void __aeabi_uidivmod(void);
static __attribute__((pcs("aapcs"),noinline)) float ss_fmul(float a, float b) { return a * b; }
static __attribute__((pcs("aapcs"),noinline)) unsigned ss_d2uiz(double a) { return (unsigned)a; }
static __attribute__((pcs("aapcs"),noinline)) int ss_fcmpeq(float a, float b) { return a == b; }
static __attribute__((pcs("aapcs"),noinline)) int ss_d2iz(double a) { return (int)a; }
static __attribute__((pcs("aapcs"),noinline)) int64_t ss_d2lz(double a) { return (int64_t)a; }
static __attribute__((pcs("aapcs"),noinline)) int ss_dcmpge(double a, double b) { return a >= b; }
extern void __aeabi_ldivmod(void);
static __attribute__((pcs("aapcs"),noinline)) float ss_d2f(double a) { return (float)a; }
static __attribute__((pcs("aapcs"),noinline)) double ss_l2d(int64_t a) { return (double)a; }
static __attribute__((pcs("aapcs"),noinline)) int ss_fcmpun(float a, float b) { return isnan(a) || isnan(b); }
static __attribute__((pcs("aapcs"),noinline)) double ss_dmul(double a, double b) { return a * b; }
static __attribute__((pcs("aapcs"),noinline)) int ss_dcmplt(double a, double b) { return a < b; }
static __attribute__((pcs("aapcs"),noinline)) double ss_f2d(float a) { return (double)a; }
static __attribute__((pcs("aapcs"),noinline)) double ss_ul2d(uint64_t a) { return (double)a; }
static __attribute__((pcs("aapcs"),noinline)) int ss_fcmple(float a, float b) { return a <= b; }
extern void __aeabi_idivmod(void);
static __attribute__((pcs("aapcs"),noinline)) float ss_fsub(float a, float b) { return a - b; }
static __attribute__((pcs("aapcs"),noinline)) double ss_ddiv(double a, double b) { return a / b; }
static __attribute__((pcs("aapcs"),noinline)) float ss_ui2f(unsigned a) { return (float)a; }
static __attribute__((pcs("aapcs"),noinline)) float ss_i2f(int a) { return (float)a; }
static __attribute__((pcs("aapcs"),noinline)) int ss_idiv(int a, int b) { return a / b; }
static __attribute__((pcs("aapcs"),noinline)) double ss_dadd(double a, double b) { return a + b; }
static __attribute__((pcs("aapcs"),noinline)) int ss_fcmpgt(float a, float b) { return a > b; }
static __attribute__((pcs("aapcs"),noinline)) double ss_dsub(double a, double b) { return a - b; }
static __attribute__((pcs("aapcs"),noinline)) int ss_f2iz(float a) { return (int)a; }

/* Restricted path adapter: no arbitrary Android absolute paths or traversal. */
static const char *ss_path(const char *p, char out[512]) {
 if(!p || !*p){errno=EINVAL;return NULL;}
 if(!strncmp(p,ROOT,strlen(ROOT))) p+=strlen(ROOT);
 else if(!strncmp(p,"/data/local/tmp/spellsword/",sizeof("/data/local/tmp/spellsword/")-1)) p+=sizeof("/data/local/tmp/spellsword/")-1;
 else if(*p=='/' || strchr(p,':')) {errno=ENOENT;return NULL;}
 if(!*p || strstr(p,"..") || strchr(p,':') || strchr(p,'\\')) {errno=EINVAL;return NULL;}
 if(snprintf(out,512,ROOT "%s",p)>=512){errno=ENAMETOOLONG;return NULL;}
 return out;
}
/* Read-only fallback for original APK assets extracted by the owner. */
static int resource_path(const char *mapped_path,char out[512]) {
 const char *p=mapped_path+strlen(ROOT);
 const char *prefixes[]={"files/Contents/Resources/","external/"};
 for(unsigned i=0;i<2;i++)if(!strncmp(p,prefixes[i],strlen(prefixes[i]))){p+=strlen(prefixes[i]);break;}
 if(!*p || strchr(p,'/') || !strcmp(p,"game.apk") || !strcmp(p,"libspellsword.so"))return 0;
 return snprintf(out,512,ROOT "original-assets/%s",p)<512;
}
/* AK152: remember successful read-only asset fallback paths on the render thread.
 * No file contents or game objects cached; writes and diagnostic mode unchanged. */
static int ak152_enabled=1;
static struct {char path[512];} ak152_paths[128];
static unsigned ak152_count,ak152_hits,ak152_misses;
static int ak152_known(const char *path){
 if(!ak152_enabled || sceKernelGetThreadId()!=ak151_thread)return 0;
 for(unsigned i=0;i<ak152_count;i++)if(!strcmp(path,ak152_paths[i].path))return 1;
 return 0;
}
static void ak152_remember(const char *path){
 if(!ak152_enabled || sceKernelGetThreadId()!=ak151_thread || ak152_count>=128 || ak152_known(path))return;
 strcpy(ak152_paths[ak152_count++].path,path);
}
static int resource_trace;
static int ss_open(const char *p,int flags,...) {
 char path[512]; if(!ss_path(p,path)){int e=errno;if(resource_trace)report("FILE OPEN rejected path=%.240s errno=%d",p?p:"<null>",e);errno=e;return -1;}
 /* Android ARM Linux flags: access mode, create, exclusive, truncate, append. */
 if((flags & ~(3|64|128|512|1024|32768|524288)) || (flags&3)==3){errno=EINVAL;return -1;}
 int f=(flags&3)==0?O_RDONLY:(flags&3)==1?O_WRONLY:O_RDWR;
 if(flags&64)f|=O_CREAT; if(flags&128)f|=O_EXCL; if(flags&512)f|=O_TRUNC; if(flags&1024)f|=O_APPEND;
 int mode=0666; if(flags&64){va_list a;va_start(a,flags);mode=va_arg(a,int);va_end(a);}
 uint64_t ak151_t=ak151_begin();int fd=open(path,f,mode),e=errno;
 if(fd<0 && e==ENOENT && (flags&~(32768|524288))==0){char alt[512];if(resource_path(path,alt)){fd=open(alt,f,mode);e=errno;if(fd>=0)report("ASSET OPEN %s",alt);}}
 if(resource_trace)report("FILE OPEN path=%.240s mapped=%.240s flags=%x fd=%d errno=%d",p,path,flags,fd,fd<0?e:0);
 errno=e;ak151_end(4,ak151_t,0);return fd;
}
static int by_atlas_pending;
static FILE *ss_fopen_impl(const char *p,const char *m){
 char path[512],alt[512];FILE *f=NULL;int e=errno;
 if(ss_path(p,path)){
  int ro=m && (!strcmp(m,"r")||!strcmp(m,"rb"));
  int known=ro && ak152_known(path) && resource_path(path,alt);
  if(known){f=fopen(alt,m);e=errno;if(f)ak152_hits++;}
  if(!f){f=fopen(path,m);e=errno;
   if(!f && e==ENOENT && ro && resource_path(path,alt)){
    f=fopen(alt,m);e=errno;if(f){ak152_remember(path);if(ak152_enabled && sceKernelGetThreadId()==ak151_thread)ak152_misses++;report("ASSET FOPEN %s",alt);}
   }
  }
 }else e=errno;
 if(resource_trace)report("FILE FOPEN path=%.240s mode=%.16s result=%08x errno=%d",p?p:"<null>",m?m:"<null>",(unsigned)(uintptr_t)f,f?0:e);
 if(f && p && (!strcmp(p,"sheet_a.PNG") || strstr(p,"/sheet_a.PNG")))by_atlas_pending=1;
 errno=e;return f;
}
static FILE * ss_fopen(const char *p,const char *m){uint64_t t=ak151_begin();FILE * r=ss_fopen_impl(p,m);ak151_end(0,t,0);return r;}
static off_t ss_trace_lseek(int fd,off_t off,int whence){off_t r=lseek(fd,off,whence);int e=errno;if(resource_trace)report("FILE SEEK fd=%d offset=%ld whence=%d result=%ld errno=%d",fd,(long)off,whence,(long)r,r<0?e:0);errno=e;return r;}
static ssize_t ss_trace_read_impl(int fd,void *buf,size_t n){ssize_t r=read(fd,buf,n);int e=errno;if(resource_trace)report("FILE READ fd=%d requested=%u result=%ld errno=%d",fd,(unsigned)n,(long)r,r<0?e:0);errno=e;return r;}
static ssize_t ss_trace_read(int fd,void *buf,size_t n){uint64_t t=ak151_begin();ssize_t r=ss_trace_read_impl(fd,buf,n);ak151_end(5,t,r>0?(uint64_t)r:0);return r;}
static int ss_remove(const char *p){char path[512];return ss_path(p,path)?remove(path):-1;}
static int ss_rename(const char *a,const char *b){char x[512],y[512];return ss_path(a,x)&&ss_path(b,y)?rename(x,y):-1;}
static int ss_logprint(int priority,const char *tag,const char *fmt,...){
 (void)priority; if(!ck_logs)return 0; if(!logfile||!fmt)return -1; fprintf(logfile,"ANDROID [%s] ",tag?tag:"");
 va_list a;va_start(a,fmt);int n=vfprintf(logfile,fmt,a);va_end(a);fputc('\n',logfile);if(aj_diagnostic)fflush(logfile);return n;
}
static void ss_bzero(void *p,size_t n){memset(p,0,n);}
static unsigned ss_sleep_impl(unsigned s){while(s){unsigned n=s>1000?1000:s;sceKernelDelayThread(n*1000000u);s-=n;}return 0;}
static unsigned ss_sleep(unsigned s){uint64_t t=ak151_begin();unsigned r=ss_sleep_impl(s);ak151_end(9,t,0);return r;}
static int ss_usleep_impl(unsigned us){return sceKernelDelayThread(us)<0?-1:0;}
static int ss_usleep(unsigned us){uint64_t t=ak151_begin();int r=ss_usleep_impl(us);ak151_end(9,t,0);return r;}
static __attribute__((pcs("aapcs"),noinline)) double ss_strtod(const char *s,char **e){return strtod(s,e);}

#include "thread_compat.h"
static __attribute__((pcs("aapcs"),noinline)) void ss_glAlphaFunc(GLenum func, GLfloat ref) { glAlphaFunc(func, ref); }
static GLfloat au_clear[4]={0,0,0,1};
static __attribute__((pcs("aapcs"),noinline)) void ss_glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) { au_clear[0]=red;au_clear[1]=green;au_clear[2]=blue;au_clear[3]=alpha;glClearColor(red, green, blue, alpha); }
static __attribute__((pcs("aapcs"),noinline)) void ss_glTranslatef(GLfloat x, GLfloat y, GLfloat z) { glTranslatef(x, y, z); }
static __attribute__((pcs("aapcs"),noinline)) void ss_glFrustumf(GLfloat left, GLfloat right, GLfloat bottom, GLfloat top, GLfloat nearVal, GLfloat farVal) { static unsigned calls; if(calls++<24) report("PROJECTION Frustumf l=%f r=%f b=%f t=%f n=%f f=%f",(double)left,(double)right,(double)bottom,(double)top,(double)nearVal,(double)farVal); glFrustumf(left, right, bottom, top, nearVal, farVal); }
static GLfloat ss_constant_size=1.0f;
static __attribute__((pcs("aapcs"),noinline)) void ss_glPointSize(GLfloat size) { if(size>0)ss_constant_size=size; glPointSize(size); }
static __attribute__((pcs("aapcs"),noinline)) void ss_glScalef(GLfloat x, GLfloat y, GLfloat z) { glScalef(x, y, z); }
static __attribute__((pcs("aapcs"),noinline)) void ss_glColor4f(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) { glColor4f(red, green, blue, alpha); }
static void ss_glViewport(GLint x, GLint y, GLsizei w, GLsizei h){ static unsigned calls; if(calls++<24) report("PROJECTION viewport x=%d y=%d w=%d h=%d",(int)x,(int)y,(int)w,(int)h); if(x==0 && y==0 && ((w==960 && h==544)||(w==480 && h==320))){ x=0; w=960; h=544; if(calls<=24)report("PROJECTION native viewport x=0 y=0 w=960 h=544"); } glViewport(x,y,w,h); }
static __attribute__((pcs("aapcs"),noinline)) void ss_glOrthof(GLfloat left, GLfloat right, GLfloat bottom, GLfloat top, GLfloat nearVal, GLfloat farVal) { static unsigned calls; if(calls++<24) report("PROJECTION Orthof l=%f r=%f b=%f t=%f n=%f f=%f",(double)left,(double)right,(double)bottom,(double)top,(double)nearVal,(double)farVal); glOrthof(left, right, bottom, top, nearVal, farVal); }
static __attribute__((pcs("aapcs"),noinline)) void ss_glRotatef(GLfloat angle, GLfloat x, GLfloat y, GLfloat z) { glRotatef(angle, x, y, z); }
static __attribute__((pcs("aapcs"),noinline)) void ss_glClearDepthf(GLclampf depth) { glClearDepthf(depth); }
/* Android ARM runtime: explicit object storage and base PCS adapters. */
static uintptr_t android_guard = 0x6d42b900u; /* diagnostic only; replace with random guard before game startup */
static unsigned int android_page_size = 4096;
static char *android_env_items[] = {NULL};
static char **android_environ = android_env_items;
static int *ss_errno_ptr(void){return &errno;}
static char *ss_getenv(const char *name){(void)name;return NULL;}
static int ss_gettimeofday(int32_t *out, void *tz){
 if(tz){errno=EINVAL;return -1;} if(!out){errno=EFAULT;return -1;}
 struct timeval tv; int rc=gettimeofday(&tv,NULL); if(rc)return rc;
 if(tv.tv_sec>INT32_MAX){errno=EOVERFLOW;return -1;}
 out[0]=(int32_t)tv.tv_sec;out[1]=(int32_t)tv.tv_usec;return 0;
}
static __attribute__((pcs("aapcs"))) int ss_signbit(double x){return !!signbit(x);}
static void ss_stack_fail(void){report("FATAL Android stack guard");sceKernelExitProcess(1);abort();}
static int ss_access(const char *p,int mode){char path[512];if(!ss_path(p,path))return -1;int r=access(path,mode);if(r<0 && errno==ENOENT && (mode==F_OK||mode==R_OK)){char alt[512];if(resource_path(path,alt))r=access(alt,mode);}return r;}
static int ss_mkdir(const char *p,int mode){char path[512];return ss_path(p,path)?mkdir(path,mode):-1;}
static int ss_rmdir(const char *p){char path[512];return ss_path(p,path)?rmdir(path):-1;}
/* ARM Linux/Bionic stat64 layout, independent of newlib field widths. */
typedef struct {
 uint64_t dev; uint32_t pad0,ino32,mode,nlink,uid,gid; uint64_t rdev;
 uint32_t pad3,pad4; int64_t size; uint32_t blksize,pad5; uint64_t blocks;
 int32_t at[2],mt[2],ct[2]; uint64_t ino;
} ss_stat64;
_Static_assert(sizeof(ss_stat64)==104 && offsetof(ss_stat64,size)==48 && offsetof(ss_stat64,ino)==96,"ARM stat64 layout");
static void ss_stat_convert(ss_stat64 *d,const struct stat *s){
 memset(d,0,sizeof(*d)); d->dev=s->st_dev;d->ino32=s->st_ino;d->ino=s->st_ino;d->mode=s->st_mode;d->nlink=s->st_nlink;d->uid=s->st_uid;d->gid=s->st_gid;d->rdev=s->st_rdev;d->size=s->st_size;d->blksize=s->st_blksize;d->blocks=s->st_blocks;d->at[0]=s->st_atime;d->mt[0]=s->st_mtime;d->ct[0]=s->st_ctime;
}
static int ss_stat(const char *p,ss_stat64 *d){char path[512];struct stat st;if(!d){errno=EINVAL;return -1;}if(!ss_path(p,path))return -1;if(stat(path,&st)){char alt[512];if(errno!=ENOENT||!resource_path(path,alt)||stat(alt,&st))return -1;}ss_stat_convert(d,&st);return 0;}
static int ss_fstat(int fd,ss_stat64 *d){struct stat st;if(!d){errno=EINVAL;return -1;}if(fstat(fd,&st))return -1;ss_stat_convert(d,&st);return 0;}
/* Vita filesystem has no POSIX symlink support in this adapter. */
static int ss_lstat(const char *p,ss_stat64 *d){return ss_stat(p,d);}
typedef struct __attribute__((packed)) {uint64_t ino;int64_t off;uint16_t reclen;uint8_t type;char name[256];} ss_dirent;
_Static_assert(offsetof(ss_dirent,name)==19,"dirent name offset");
typedef struct {DIR *native;ss_dirent entry;int64_t offset;} ss_dir;
static ss_dir *ss_opendir(const char *p){char path[512];if(!ss_path(p,path))return NULL;DIR *n=opendir(path);if(!n)return NULL;ss_dir *d=calloc(1,sizeof(*d));if(!d){closedir(n);return NULL;}d->native=n;return d;}
static ss_dirent *ss_readdir(ss_dir *d){if(!d){errno=EINVAL;return NULL;}struct dirent *e=readdir(d->native);if(!e)return NULL;memset(&d->entry,0,sizeof(d->entry));d->entry.ino=0;d->entry.off=++d->offset;d->entry.reclen=sizeof(ss_dirent);d->entry.type=0;snprintf(d->entry.name,sizeof(d->entry.name),"%s",e->d_name);return &d->entry;}
static int ss_closedir(ss_dir *d){if(!d){errno=EINVAL;return -1;}int r=closedir(d->native);free(d);return r;}
static void *ss_dlopen(const char *,int);static void *ss_dlsym(void *,const char *);static int ss_dlclose(void *);static char *ss_dlerror(void);

/* Restricted Android anonymous private mappings, exact whole-region unmap. */
static pthread_mutex_t vm_lock=PTHREAD_MUTEX_INITIALIZER;
static struct {void *p;size_t n;} vm[64];
static int ss_aligned_alloc(void **out,size_t alignment,size_t size){
 void *raw=malloc(size+alignment-1+sizeof(void*));if(!raw)return ENOMEM;
 uintptr_t base=(uintptr_t)raw+sizeof(void*), aligned=(base+alignment-1)&~(uintptr_t)(alignment-1);
 ((void**)aligned)[-1]=raw;*out=(void*)aligned;return 0;
}
static void ss_aligned_free(void *p){if(p)free(((void**)p)[-1]);}
static void *ss_mmap(void *addr,size_t n,int prot,int flags,int fd,int32_t off){
 if(addr||!n||n>32*1024*1024||prot!=3||flags!=0x22||fd!=-1||off){errno=EINVAL;return (void*)-1;}
 size_t rounded=(n+4095)&~(size_t)4095;
 pthread_mutex_lock(&vm_lock);
 for(int i=0;i<64;i++)if(!vm[i].p){void *p=NULL;int rc=ss_aligned_alloc(&p,4096,rounded);if(rc){pthread_mutex_unlock(&vm_lock);errno=rc;return (void*)-1;}memset(p,0,rounded);vm[i].p=p;vm[i].n=rounded;pthread_mutex_unlock(&vm_lock);return p;}
 pthread_mutex_unlock(&vm_lock);errno=ENOMEM;return (void*)-1;
}
static int ss_munmap(void *p,size_t n){
 if(!p||!n||n>32*1024*1024){errno=EINVAL;return -1;}size_t rounded=(n+4095)&~(size_t)4095;
 pthread_mutex_lock(&vm_lock);for(int i=0;i<64;i++)if(vm[i].p==p&&vm[i].n==rounded){ss_aligned_free(p);vm[i].p=NULL;vm[i].n=0;pthread_mutex_unlock(&vm_lock);return 0;}pthread_mutex_unlock(&vm_lock);errno=EINVAL;return -1;
}
static pthread_mutex_t fini_lock=PTHREAD_MUTEX_INITIALIZER;
static struct {void (*fn)(void*);void (*plain)(void);void *arg,*dso;int active;} fini[1024];
static unsigned fini_count;
static int ss_register(void (*fn)(void*),void (*plain)(void),void *arg,void *dso){
 if(!fn&&!plain)return -1;pthread_mutex_lock(&fini_lock);if(fini_count==1024){pthread_mutex_unlock(&fini_lock);return -1;}unsigned i=fini_count++;fini[i].fn=fn;fini[i].plain=plain;fini[i].arg=arg;fini[i].dso=dso;fini[i].active=1;pthread_mutex_unlock(&fini_lock);return 0;
}
static int ss_cxa_atexit(void (*fn)(void*),void *arg,void *dso){return ss_register(fn,NULL,arg,dso);}
static int ss_atexit(void (*fn)(void)){return ss_register(NULL,fn,NULL,NULL);}
static void ss_cxa_finalize(void *dso){
 for(;;){pthread_mutex_lock(&fini_lock);int i;for(i=(int)fini_count-1;i>=0;i--)if(fini[i].active&&(!dso||fini[i].dso==dso))break;
 if(i<0){pthread_mutex_unlock(&fini_lock);return;}fini[i].active=0;void (*fn)(void*)=fini[i].fn;void (*plain)(void)=fini[i].plain;void *arg=fini[i].arg;pthread_mutex_unlock(&fini_lock);if(fn)fn(arg);else plain();}
}


/* Android identity and restricted process services. */
typedef struct {char sysname[65],nodename[65],release[65],version[65],machine[65],domainname[65];} ss_uts;
static int ss_uname(ss_uts *u){if(!u){errno=EFAULT;return -1;}memset(u,0,sizeof(*u));strcpy(u->sysname,"Linux");strcpy(u->nodename,"spellsword");strcpy(u->release,"3.0.0");strcpy(u->version,"Vita compatibility");strcpy(u->machine,"armv7l");return 0;}
static int ss_getpid(void){return 1;}
static unsigned ss_getuid(void){return 10000;}
static int ss_gethostname(char *p,size_t n){if(!p||n<11){errno=EINVAL;return -1;}memcpy(p,"spellsword",11);return 0;}
static char *ss_getcwd(char *p,size_t n){const char path[]="/data/local/tmp/spellsword";if(!p){errno=EINVAL;return NULL;}if(n<sizeof(path)){errno=ERANGE;return NULL;}memcpy(p,path,sizeof(path));return p;}
static int ss_chdir(const char *p){if(p&&(!strcmp(p,".")||!strcmp(p,ROOT)||!strcmp(p,"/data/local/tmp/spellsword")||!strcmp(p,"/data/local/tmp/spellsword/")))return 0;errno=ENOENT;return -1;}
static char *ss_basename(char *p){static char dot[]=".",slash[]="/";if(!p||!*p)return dot;size_t n=strlen(p);while(n>1&&p[n-1]=='/')p[--n]=0;if(n==1&&p[0]=='/')return slash;char *q=strrchr(p,'/');return q?q+1:p;}
/* Bionic historical struct tm: nine ints, long offset, zone pointer. */
typedef struct {int32_t sec,min,hour,mday,mon,year,wday,yday,isdst,gmtoff;const char *zone;} ss_tm;
static ss_tm ss_tm_value;
static ss_tm *ss_gmtime(const int32_t *t){if(!t){errno=EINVAL;return NULL;}time_t v=*t;struct tm b; if(!gmtime_r(&v,&b))return NULL;ss_tm_value=(ss_tm){b.tm_sec,b.tm_min,b.tm_hour,b.tm_mday,b.tm_mon,b.tm_year,b.tm_wday,b.tm_yday,b.tm_isdst,0,"UTC"};return &ss_tm_value;}
static int ss_fork(void){errno=ENOSYS;return -1;}
static int ss_execve(const char *p,char *const a[],char *const e[]){(void)p;(void)a;(void)e;errno=ENOSYS;return -1;}
static int ss_wait4(int p,int *status,int options,void *usage){(void)p;(void)status;(void)options;(void)usage;errno=ECHILD;return -1;}
static int ss_kill(int p,int sig){if(p==1&&sig==0)return 0;errno=ENOSYS;return -1;}
static int ss_symlink(const char *a,const char *b){(void)a;(void)b;errno=ENOSYS;return -1;}
static int ss_readlink(const char *a,char *b,size_t n){(void)a;(void)b;(void)n;errno=ENOSYS;return -1;}
static int ss_pipe(int *p){(void)p;errno=ENOSYS;return -1;}
static int ss_dup2(int a,int b){(void)a;(void)b;errno=ENOSYS;return -1;}


/* Offline policy: no native network initialization or external traffic. */
static int ss_net_fail(void){errno=ENETDOWN;return -1;}
static int ss_socket(int a,int b,int c){(void)a;(void)b;(void)c;return ss_net_fail();}
static int ss_connect(int fd,const void *a,unsigned n){(void)fd;(void)a;(void)n;return ss_net_fail();}
static int ss_send(int fd,const void *p,size_t n,int f){(void)fd;(void)p;(void)n;(void)f;return ss_net_fail();}
static int ss_recv(int fd,void *p,size_t n,int f){(void)fd;(void)p;(void)n;(void)f;return ss_net_fail();}
static int ss_accept(int fd,void *a,unsigned *n){(void)fd;(void)a;(void)n;return ss_net_fail();}
static void *ss_gethostbyname(const char *n){(void)n;ss_net_fail();return NULL;}
static void *ss_gethostbyaddr(const void *a,unsigned n,int f){(void)a;(void)n;(void)f;ss_net_fail();return NULL;}
/* Historical Bionic EAI_AGAIN = 2. */
static int ss_getaddrinfo(const char *n,const char *s,const void *h,void **r){(void)n;(void)s;(void)h;if(r)*r=NULL;return 2;}
static void ss_freeaddrinfo(void *p){(void)p;}
static const char *ss_gai_strerror(int e){return e==0?"Success":e==2?"Temporary failure in name resolution":"Unsupported address lookup";}
static uint32_t ss_inet_addr(const char *s){unsigned char b[4];uint32_t r;if(!s)return UINT32_MAX;for(int i=0;i<4;i++){unsigned v=0,k=0;while(*s>='0'&&*s<='9'){if(++k>3)return UINT32_MAX;v=v*10+(*s++-'0');}if(!k||v>255)return UINT32_MAX;b[i]=v;if(i<3){if(*s++!='.')return UINT32_MAX;}else if(*s)return UINT32_MAX;}memcpy(&r,b,4);return r;}
static const char *ss_inet_ntop(int af,const void *src,char *dst,unsigned n){if(af!=2){errno=EAFNOSUPPORT;return NULL;}if(!src||!dst){errno=EINVAL;return NULL;}const unsigned char *b=src;char tmp[16];int k=snprintf(tmp,sizeof(tmp),"%u.%u.%u.%u",(unsigned)b[0],(unsigned)b[1],(unsigned)b[2],(unsigned)b[3]);if(k<0||(unsigned)k>=n){errno=ENOSPC;return NULL;}memcpy(dst,tmp,k+1);return dst;}
static char ss_ipv4_buf[16];
static char *ss_inet_ntoa(uint32_t a){return (char*)ss_inet_ntop(2,&a,ss_ipv4_buf,sizeof(ss_ipv4_buf));}
static int ss_select(int n,void *r,void *w,void *e,void *t){(void)n;(void)r;(void)w;(void)e;(void)t;errno=ENOSYS;return -1;}

/* Restricted Linux ARM service adapters. No host account database. */
static int ss_fcntl(int fd,int cmd,...){
 struct stat st;if(fstat(fd,&st))return -1;
 if(cmd==1)return 0; /* F_GETFD: no close-on-exec in this runtime */
 if(cmd==2){va_list ap;va_start(ap,cmd);int flags=va_arg(ap,int);va_end(ap);if(flags==0)return 0;}
 errno=ENOSYS;return -1;
}
static int ss_ioctl(int fd,unsigned long req,...){(void)req;struct stat st;if(fstat(fd,&st))return -1;errno=ENOTTY;return -1;}
static int ss_ftruncate(int fd,int32_t n){if(n<0){errno=EINVAL;return -1;}return ftruncate(fd,n);}
static int ss_fsync(int fd){return fsync(fd);}
static void *ss_getpwuid(unsigned uid){(void)uid;errno=0;return NULL;}
static void *ss_getgrgid(unsigned gid){(void)gid;errno=0;return NULL;}
static int ss_sched_min(int policy){switch(policy){case 0:return 0;case 1:case 2:return 1;default:errno=EINVAL;return -1;}}
/* Do not expose the native allocator's program break. */
static void *ss_sbrk(intptr_t increment){(void)increment;errno=ENOMEM;return (void*)-1;}

/* Fatal termination must never return into Android code. */
static __attribute__((noreturn)) void ss_abort(void){report("FATAL Android abort");sceKernelExitProcess(134);abort();}
static __attribute__((noreturn)) void ss_exit(int status){report("Android exit status=%d",status);ss_cxa_finalize(NULL);if(logfile)fflush(logfile);sceKernelExitProcess(status);abort();}
extern void ss_uw_0(void) __asm__("_Unwind_Complete");
extern void ss_uw_1(void) __asm__("_Unwind_DeleteException");
extern void ss_uw_2(void) __asm__("_Unwind_VRS_Get");
extern void ss_uw_3(void) __asm__("_Unwind_VRS_Set");
extern void ss_uw_4(void) __asm__("_Unwind_RaiseException");
extern void ss_uw_5(void) __asm__("_Unwind_Resume");
extern void ss_uw_6(void) __asm__("_Unwind_Resume_or_Rethrow");
extern void ss_uw_7(void) __asm__("__gnu_unwind_frame");
extern void ss_uw_8(void) __asm__("_Unwind_GetDataRelBase");
extern void ss_uw_9(void) __asm__("_Unwind_GetLanguageSpecificData");
extern void ss_uw_10(void) __asm__("_Unwind_GetRegionStart");
extern void ss_uw_11(void) __asm__("_Unwind_GetTextRelBase");
extern int ss_context_save(void *) __attribute__((returns_twice));
extern void ss_context_restore(void *,int) __attribute__((noreturn));
/* Android Bionic FP_* values, not the native newlib enum. */
static __attribute__((pcs("aapcs"),noinline)) int ss_fpclassifyd(double x){
 uint64_t bits; memcpy(&bits,&x,sizeof(bits));
 unsigned exp=(unsigned)((bits>>52)&0x7ffu);
 uint64_t frac=bits&UINT64_C(0x000fffffffffffff);
 if(!exp)return frac?8:16;
 if(exp==0x7ffu)return frac?2:1;
 return 4;
}
/* Virtual SIGCHLD disposition: no child processes exist in this runtime. */
typedef struct { uint32_t handler, mask, flags, restorer; } ss_sigaction32;
_Static_assert(sizeof(ss_sigaction32)==16,"Android ARM sigaction layout");
static pthread_mutex_t ss_signal_lock=PTHREAD_MUTEX_INITIALIZER;
static ss_sigaction32 ss_child_action;
static int ss_sigaction(int sig,const ss_sigaction32 *act,ss_sigaction32 *old){
 if(sig!=17){errno=(sig<=0||sig>64||sig==9||sig==19)?EINVAL:ENOSYS;return -1;}
 ss_sigaction32 next;
 if(act){memcpy(&next,act,sizeof(next));
  if(next.handler==UINT32_MAX){errno=EINVAL;return -1;}
  if(next.flags & ~0xdc000007u){errno=EINVAL;return -1;}
  next.mask &= ~((1u<<8)|(1u<<18));
 }
 pthread_mutex_lock(&ss_signal_lock);
 if(old)memcpy(old,&ss_child_action,sizeof(*old));
 if(act)ss_child_action=next;
 pthread_mutex_unlock(&ss_signal_lock);
 return 0;
}

/* Client-memory OES point sizes; no buffer-object support. */
#define SS_POINT_SIZE_ARRAY 0x8B9C
static const unsigned char *ss_sizes;
static int objc_probe_frame=-1;
static unsigned ak_uploads;
static uint64_t ak_upload_us;
static uint64_t ak_tex_begin(void){return ck_logs?sceKernelGetProcessTimeWide():0;}
static void ak_tex_end(uint64_t start){if(start){ak_uploads++;ak_upload_us+=sceKernelGetProcessTimeWide()-start;}}

static void ss_glGenTextures(GLsizei n, GLuint *ids){
 report("TEX GEN BEGIN frame=%d n=%d",objc_probe_frame,(int)n);
 glGenTextures(n,ids);
 report("TEX GEN END first=%u",(unsigned)((n>0&&ids)?ids[0]:0));
}
/* Capture only the three original alpha masks from the game's decoded atlas. */
static unsigned char by_mask[3][32][32];
static int by_ready;
static const int by_w[3]={32,30,32},by_ax[3]={479,481,479},by_ay[3]={292,230,260};
static void by_capture(int w,int h,const unsigned char *p){
 if(!by_atlas_pending || w!=1024 || h!=512 || !p)return;
 by_atlas_pending=0;by_ready=1;
 for(int j=0;j<3;j++){
  int n=0;for(int y=0;y<by_w[j];y++)for(int x=0;x<by_w[j];x++){
   unsigned char a=p[4*((by_ay[j]+y)*w+by_ax[j]+x)+3];
   by_mask[j][y][x]=a!=0;n+=a!=0;
  }
  report("BY mask option=%d opaque=%d size=%d",j,n,by_w[j]);
  if(n<by_w[j] || n>=by_w[j]*by_w[j])by_ready=0;
 }
 report("BY atlas ready=%d",by_ready);
}
static void ss_glTexImage2D(GLenum target, GLint level, GLint internal, GLsizei w, GLsizei h, GLint border, GLenum format, GLenum type, const void *pixels){
 report("TEX UPLOAD BEGIN frame=%d target=%x level=%d internal=%x size=%dx%d border=%d format=%x type=%x pixels=%08x",objc_probe_frame,(unsigned)target,(int)level,(unsigned)internal,(int)w,(int)h,(int)border,(unsigned)format,(unsigned)type,(unsigned)(uintptr_t)pixels);
 if(level==0 && format==GL_RGBA && type==GL_UNSIGNED_BYTE)by_capture(w,h,pixels);
 uint64_t ak_t=ak_tex_begin();
 glTexImage2D(target,level,internal,w,h,border,format,type,pixels);
 ak_tex_end(ak_t);
 report("TEX UPLOAD END frame=%d",objc_probe_frame);
}
static void ss_glCompressedTexImage2D(GLenum target, GLint level, GLenum internal, GLsizei w, GLsizei h, GLint border, GLsizei size, const void *pixels){
 report("TEX COMPRESSED BEGIN frame=%d target=%x level=%d internal=%x size=%dx%d bytes=%d pixels=%08x",objc_probe_frame,(unsigned)target,(int)level,(unsigned)internal,(int)w,(int)h,(int)size,(unsigned)(uintptr_t)pixels);
 uint64_t ak_t=ak_tex_begin();
 glCompressedTexImage2D(target,level,internal,w,h,border,size,pixels);
 ak_tex_end(ak_t);
 report("TEX COMPRESSED END frame=%d",objc_probe_frame);
}
static GLenum ss_size_type, ss_gl_error;
static size_t ss_size_stride;
static int ss_size_enabled;
static unsigned ss_point_draws, ak2_points, ak2_batches, ak2_audio;
static uint64_t ak2_audio_us;
static int ak3_active;
static unsigned ak3_draws,ak3_indexed,ak3_tri,ak3_points,ak3_other;
static uint64_t ak3_vertices,ak4_draw_us,ak4_draw_max;
static void ak3_count(GLenum mode, GLsizei count, int indexed){
 if(!ak3_active)return;
 ak3_draws++;ak3_indexed+=indexed;
 if(count>0)ak3_vertices+=(unsigned)count;
 if(mode==GL_TRIANGLES || mode==GL_TRIANGLE_STRIP || mode==GL_TRIANGLE_FAN)ak3_tri++;
 else if(mode==GL_POINTS)ak3_points++;else ak3_other++;
}
static void ss_error(GLenum e){if(!ss_gl_error)ss_gl_error=e;}
static GLenum ss_glGetError(void){GLenum e=ss_gl_error;ss_gl_error=0;return e?e:glGetError();}
static void ss_glPointSizePointerOES(GLenum type,GLsizei stride,const void *ptr){
 if(type!=GL_FLOAT&&type!=GL_FIXED){ss_error(GL_INVALID_ENUM);return;}
 if(stride<0){ss_error(GL_INVALID_VALUE);return;}
 ss_sizes=ptr;ss_size_type=type;ss_size_stride=stride?(size_t)stride:4;
}
static void ss_glEnableClientState(GLenum a){if(a==SS_POINT_SIZE_ARRAY)ss_size_enabled=1;else glEnableClientState(a);}
static void ss_glDisableClientState(GLenum a){if(a==SS_POINT_SIZE_ARRAY)ss_size_enabled=0;else glDisableClientState(a);}
static int ss_size_at(unsigned i,GLfloat *out){
 if(!ss_sizes||!ss_size_stride||i>(UINTPTR_MAX-(uintptr_t)ss_sizes-3)/ss_size_stride){ss_error(GL_INVALID_OPERATION);return 0;}
 const unsigned char *p=ss_sizes+(size_t)i*ss_size_stride;
 if(ss_size_type==GL_FLOAT)memcpy(out,p,4);else{int32_t v;memcpy(&v,p,4);*out=(GLfloat)v/65536.0f;}
 if(!isfinite(*out)||*out<=0){ss_error(GL_INVALID_VALUE);return 0;}return 1;
}
/* Bounded snapshots of actual fixed-function state, without dereferencing game pointers. */
static unsigned diag_draw,diag_total;
static GLuint diag_texture;
static GLint diag_vsize,diag_tsize;
static GLenum diag_vtype,diag_ttype;
static GLsizei diag_vstride,diag_tstride;
static const void *diag_vptr,*diag_tptr;
static void diag_bind(GLenum target,GLuint tex){if(target==GL_TEXTURE_2D)diag_texture=tex;glBindTexture(target,tex);}
static void diag_vertex(GLint size,GLenum type,GLsizei stride,const void *ptr){diag_vsize=size;diag_vtype=type;diag_vstride=stride;diag_vptr=ptr;glVertexPointer(size,type,stride,ptr);}
static void diag_uv(GLint size,GLenum type,GLsizei stride,const void *ptr){diag_tsize=size;diag_ttype=type;diag_tstride=stride;diag_tptr=ptr;glTexCoordPointer(size,type,stride,ptr);}
/* Trace the source of matrix changes, retaining the original GL behavior. */
static int diag_matrix_frame=-2;
static unsigned diag_matrix_count;
static int diag_force_clear, diag_modulate=1;
static unsigned diag_clear_calls, diag_clear_mask, diag_env_calls;
static GLint diag_env_mode=GL_MODULATE;
static void diag_clear(GLbitfield mask){diag_clear_calls++;diag_clear_mask|=mask;glClear(mask);}
static void diag_env(GLenum target,GLenum pname,GLint param){
 if(target==GL_TEXTURE_ENV && pname==GL_TEXTURE_ENV_MODE){diag_env_mode=param;diag_env_calls++;if(aj_diagnostic)report("TEXENV frame=%d requested=%x",objc_probe_frame,(unsigned)param);if(diag_modulate && param==GL_REPLACE)param=GL_MODULATE;}
 glTexEnvi(target,pname,param);
}

static int diag_matrix_sample(void){
 if(!ck_logs || !aj_diagnostic || objc_probe_frame<0 || objc_probe_frame%120!=0)return 0;
 if(diag_matrix_frame!=objc_probe_frame){diag_matrix_frame=objc_probe_frame;diag_matrix_count=0;}
 return diag_matrix_count++<256;
}
static __attribute__((pcs("aapcs"),noinline)) void diag_scale(GLfloat x,GLfloat y,GLfloat z){
 if(diag_matrix_sample())report("MATRIX SCALE frame=%d draw=%u caller=%08x xyz=%f,%f,%f",objc_probe_frame,diag_draw,(unsigned)(uintptr_t)__builtin_return_address(0),(double)x,(double)y,(double)z);
 glScalef(x,y,z);
}
static __attribute__((noinline)) void diag_mult(const GLfloat *m){
 if(diag_matrix_sample())report("MATRIX MULT frame=%d draw=%u caller=%08x diag=%f,%f,%f translation=%f,%f,%f",objc_probe_frame,diag_draw,(unsigned)(uintptr_t)__builtin_return_address(0),(double)m[0],(double)m[5],(double)m[10],(double)m[12],(double)m[13],(double)m[14]);
 glMultMatrixf(m);
}
static void diag_snapshot(GLenum mode,GLsizei count,int indexed){
 if(objc_probe_frame<0 || !ck_logs)return;
 unsigned n=diag_draw++;diag_total++;
 if(!aj_diagnostic)return;
 if(n>=32 || !(objc_probe_frame<5 || objc_probe_frame%120==0))return;
 GLfloat mv[16]={0},pr[16]={0};GLint vp[4]={0};
 glGetFloatv(GL_MODELVIEW_MATRIX,mv);glGetFloatv(GL_PROJECTION_MATRIX,pr);glGetIntegerv(GL_VIEWPORT,vp);
 report("DRAW frame=%d n=%u mode=%x count=%d indexed=%d tex=%u viewport=%d,%d,%d,%d",objc_probe_frame,n,(unsigned)mode,(int)count,indexed,(unsigned)diag_texture,vp[0],vp[1],vp[2],vp[3]);
 report("DRAW arrays vertex=%d/%x/%d/%08x uv=%d/%x/%d/%08x",diag_vsize,(unsigned)diag_vtype,(int)diag_vstride,(unsigned)(uintptr_t)diag_vptr,diag_tsize,(unsigned)diag_ttype,(int)diag_tstride,(unsigned)(uintptr_t)diag_tptr);
 for(int j=0;j<4;j++)report("DRAW matrix col=%d mv=%f,%f,%f,%f pr=%f,%f,%f,%f",j,(double)mv[j*4],(double)mv[j*4+1],(double)mv[j*4+2],(double)mv[j*4+3],(double)pr[j*4],(double)pr[j*4+1],(double)pr[j*4+2],(double)pr[j*4+3]);
}
static void ak4_arrays_impl(GLenum mode,GLint first,GLsizei count){
 ak3_count(mode,count,0);
 diag_snapshot(mode,count,0);
 if(mode!=GL_POINTS||!ss_size_enabled){glDrawArrays(mode,first,count);return;}
 if(first<0||count<0||(count&&first>INT_MAX-(count-1))){ss_error(GL_INVALID_VALUE);return;}
 GLsizei start=0, n=0; GLfloat size=0;
 for(GLsizei j=0;j<count;j++){
  GLfloat v; if(!ss_size_at((unsigned)(first+j),&v))break;
  if(n && (v!=size || aj_diagnostic)){
   glPointSize(size);glDrawArrays(mode,first+start,n);ss_point_draws++;ak2_batches++;ak2_points+=n;n=0;
  }
  if(!n){start=j;size=v;}n++;
 }
 if(n){glPointSize(size);glDrawArrays(mode,first+start,n);ss_point_draws++;ak2_batches++;ak2_points+=n;}
 glPointSize(ss_constant_size);
}
static void ak4_elements_impl(GLenum mode,GLsizei count,GLenum type,const void *indices){
 ak3_count(mode,count,1);
 diag_snapshot(mode,count,1);
 if(mode!=GL_POINTS||!ss_size_enabled){glDrawElements(mode,count,type,indices);return;}
 if(count<0){ss_error(GL_INVALID_VALUE);return;}
 if(type!=GL_UNSIGNED_SHORT&&type!=GL_UNSIGNED_BYTE){ss_error(GL_INVALID_ENUM);return;}
 if(count&&!indices){ss_error(GL_INVALID_OPERATION);return;}
 uint16_t batch[128]; GLsizei n=0; GLfloat size=0;
 for(GLsizei j=0;j<count;j++){
  uint16_t i=0; GLfloat v; const unsigned char *p=(const unsigned char*)indices+(size_t)j*(type==GL_UNSIGNED_SHORT?2:1);
  if(type==GL_UNSIGNED_SHORT)memcpy(&i,p,2);else i=*p;
  if(!ss_size_at(i,&v))break;
  if(n && (v!=size || n==128 || aj_diagnostic)){
   glPointSize(size);glDrawElements(mode,n,GL_UNSIGNED_SHORT,batch);ss_point_draws++;ak2_batches++;ak2_points+=n;n=0;
  }
  if(!n)size=v;batch[n++]=i;
 }
 if(n){glPointSize(size);glDrawElements(mode,n,GL_UNSIGNED_SHORT,batch);ss_point_draws++;ak2_batches++;ak2_points+=n;}
 glPointSize(ss_constant_size);
}

static void ak4_draw_done(uint64_t t){if(t){uint64_t d=sceKernelGetProcessTimeWide()-t;ak4_draw_us+=d;if(d>ak4_draw_max)ak4_draw_max=d;}}
static void ss_glDrawArrays(GLenum mode,GLint first,GLsizei count){uint64_t t=ak3_active?sceKernelGetProcessTimeWide():0;ak4_arrays_impl(mode,first,count);ak4_draw_done(t);}
static void ss_glDrawElements(GLenum mode,GLsizei count,GLenum type,const void *indices){uint64_t t=ak3_active?sceKernelGetProcessTimeWide():0;ak4_elements_impl(mode,count,type,indices);ak4_draw_done(t);}
#define ENTRY(x) {#x, (uintptr_t)&x}

/* Historical ARM32 Bionic standard stream tokens, not native FILE objects. */
typedef struct { uint32_t prefix[3]; uint16_t flags; int16_t fd; uint32_t reserved[17]; } ss_stream;
_Static_assert(sizeof(ss_stream)==84,"Bionic FILE stride");
static struct { uint32_t before; ss_stream stream[3]; uint32_t after; } ss_stdio={0x12345678,{{.flags=4,.fd=0},{.flags=8,.fd=1},{.flags=10,.fd=2}},0x87654321};
static FILE *ss_native_stream(FILE *f){
 uintptr_t p=(uintptr_t)f,b=(uintptr_t)ss_stdio.stream;
 if(p>=b&&p-b<sizeof(ss_stdio.stream)){
  if((p-b)%84){errno=EINVAL;return NULL;}
  switch((p-b)/84){case 0:return stdin;case 1:case 2:return logfile;}
 }
 return f;
}
static int ss_fclose_impl(FILE *f){if((uintptr_t)f-(uintptr_t)ss_stdio.stream<sizeof(ss_stdio.stream)){errno=ENOTSUP;return EOF;}return f?fclose(f):EOF;}
static int ss_fclose(FILE *f){uint64_t t=ak151_begin();int r=ss_fclose_impl(f);ak151_end(3,t,0);return r;}
static size_t ss_fread_impl(void *p,size_t a,size_t b,FILE *f){f=ss_native_stream(f);return f?fread(p,a,b,f):0;}
static size_t ss_fread(void *p,size_t a,size_t b,FILE *f){uint64_t t=ak151_begin();size_t r=ss_fread_impl(p,a,b,f);ak151_end(1,t,(uint64_t)a*r);return r;}
static size_t ss_fwrite(const void *p,size_t a,size_t b,FILE *f){f=ss_native_stream(f);return f==logfile&&!ck_logs?b:f?fwrite(p,a,b,f):0;}
static int ss_fseek_impl(FILE *f,long o,int w){f=ss_native_stream(f);return f?fseek(f,o,w):-1;}
static int ss_fseek(FILE *f,long o,int w){uint64_t t=ak151_begin();int r=ss_fseek_impl(f,o,w);ak151_end(2,t,0);return r;}
static long ss_ftell(FILE *f){f=ss_native_stream(f);return f?ftell(f):-1;}
static void ss_rewind(FILE *f){f=ss_native_stream(f);if(f)rewind(f);}
static int ss_fflush(FILE *f){if(!f)return fflush(NULL);f=ss_native_stream(f);return f?fflush(f):EOF;}
static int ss_fputc(int c,FILE *f){f=ss_native_stream(f);return f==logfile&&!ck_logs?c:f?fputc(c,f):EOF;}
static int ss_fputs(const char *p,FILE *f){f=ss_native_stream(f);return f==logfile&&!ck_logs?0:f?fputs(p,f):EOF;}
static int ss_vfprintf(FILE *f,const char *fmt,va_list ap){f=ss_native_stream(f);return f==logfile&&!ck_logs?0:f?vfprintf(f,fmt,ap):-1;}
static int ss_fprintf(FILE *f,const char *fmt,...){va_list ap;va_start(ap,fmt);int n=ss_vfprintf(f,fmt,ap);va_end(ap);return n;}

static const struct { const char *name; uintptr_t addr; } bindings[] = {
 {"__sF",(uintptr_t)ss_stdio.stream},
 {"sigaction",(uintptr_t)&ss_sigaction},
 {"__fpclassifyd",(uintptr_t)&ss_fpclassifyd},
 {"setjmp",(uintptr_t)&ss_context_save},
 {"longjmp",(uintptr_t)&ss_context_restore},
 {"_Unwind_Complete",(uintptr_t)&ss_uw_0},
 {"_Unwind_DeleteException",(uintptr_t)&ss_uw_1},
 {"_Unwind_VRS_Get",(uintptr_t)&ss_uw_2},
 {"_Unwind_VRS_Set",(uintptr_t)&ss_uw_3},
 {"_Unwind_RaiseException",(uintptr_t)&ss_uw_4},
 {"_Unwind_Resume",(uintptr_t)&ss_uw_5},
 {"_Unwind_Resume_or_Rethrow",(uintptr_t)&ss_uw_6},
 {"__gnu_unwind_frame",(uintptr_t)&ss_uw_7},
 {"_Unwind_GetDataRelBase",(uintptr_t)&ss_uw_8},
 {"_Unwind_GetLanguageSpecificData",(uintptr_t)&ss_uw_9},
 {"_Unwind_GetRegionStart",(uintptr_t)&ss_uw_10},
 {"_Unwind_GetTextRelBase",(uintptr_t)&ss_uw_11},
 {"abort",(uintptr_t)&ss_abort},
 {"exit",(uintptr_t)&ss_exit},
 {"fcntl",(uintptr_t)&ss_fcntl},
 {"ioctl",(uintptr_t)&ss_ioctl},
 {"ftruncate",(uintptr_t)&ss_ftruncate},
 {"fsync",(uintptr_t)&ss_fsync},
 {"getpwuid",(uintptr_t)&ss_getpwuid},
 {"getgrgid",(uintptr_t)&ss_getgrgid},
 {"sched_get_priority_min",(uintptr_t)&ss_sched_min},
 {"sbrk",(uintptr_t)&ss_sbrk},

 {"socket",(uintptr_t)&ss_socket},
 {"connect",(uintptr_t)&ss_connect},
 {"send",(uintptr_t)&ss_send},
 {"recv",(uintptr_t)&ss_recv},
 {"accept",(uintptr_t)&ss_accept},
 {"gethostbyname",(uintptr_t)&ss_gethostbyname},
 {"gethostbyaddr",(uintptr_t)&ss_gethostbyaddr},
 {"getaddrinfo",(uintptr_t)&ss_getaddrinfo},
 {"freeaddrinfo",(uintptr_t)&ss_freeaddrinfo},
 {"gai_strerror",(uintptr_t)&ss_gai_strerror},
 {"inet_addr",(uintptr_t)&ss_inet_addr},
 {"inet_ntoa",(uintptr_t)&ss_inet_ntoa},
 {"inet_ntop",(uintptr_t)&ss_inet_ntop},
 {"select",(uintptr_t)&ss_select},

 {"uname",(uintptr_t)&ss_uname},
 {"getpid",(uintptr_t)&ss_getpid},
 {"getuid",(uintptr_t)&ss_getuid},
 {"gethostname",(uintptr_t)&ss_gethostname},
 {"getcwd",(uintptr_t)&ss_getcwd},
 {"chdir",(uintptr_t)&ss_chdir},
 {"basename",(uintptr_t)&ss_basename},
 {"gmtime",(uintptr_t)&ss_gmtime},
 {"fork",(uintptr_t)&ss_fork},
 {"execve",(uintptr_t)&ss_execve},
 {"__wait4",(uintptr_t)&ss_wait4},
 {"kill",(uintptr_t)&ss_kill},
 {"symlink",(uintptr_t)&ss_symlink},
 {"readlink",(uintptr_t)&ss_readlink},
 {"pipe",(uintptr_t)&ss_pipe},
 {"dup2",(uintptr_t)&ss_dup2},

 {"mmap",(uintptr_t)&ss_mmap},
 {"munmap",(uintptr_t)&ss_munmap},
 {"__cxa_atexit",(uintptr_t)&ss_cxa_atexit},
 {"__cxa_finalize",(uintptr_t)&ss_cxa_finalize},
 {"atexit",(uintptr_t)&ss_atexit},
 {"stat",(uintptr_t)&ss_stat},
 {"fstat",(uintptr_t)&ss_fstat},
 {"lstat",(uintptr_t)&ss_lstat},
 {"opendir",(uintptr_t)&ss_opendir},
 {"readdir",(uintptr_t)&ss_readdir},
 {"closedir",(uintptr_t)&ss_closedir},
 {"dlopen",(uintptr_t)&ss_dlopen},
 {"dlsym",(uintptr_t)&ss_dlsym},
 {"dlclose",(uintptr_t)&ss_dlclose},
 {"dlerror",(uintptr_t)&ss_dlerror},

 {"__stack_chk_guard",(uintptr_t)&android_guard},
 {"__page_size",(uintptr_t)&android_page_size},
 {"environ",(uintptr_t)&android_environ},
 {"__errno",(uintptr_t)&ss_errno_ptr},
 {"getenv",(uintptr_t)&ss_getenv},
 {"gettimeofday",(uintptr_t)&ss_gettimeofday},
 {"__signbit",(uintptr_t)&ss_signbit},
 {"__stack_chk_fail",(uintptr_t)&ss_stack_fail},
 {"access",(uintptr_t)&ss_access},
 {"mkdir",(uintptr_t)&ss_mkdir},
 {"rmdir",(uintptr_t)&ss_rmdir},
 ENTRY(srand48), ENTRY(lrand48),

 ENTRY(glEnable),
 {"glTexCoordPointer",(uintptr_t)&diag_uv},
 {"glEnableClientState",(uintptr_t)&ss_glEnableClientState},
 ENTRY(glMatrixMode),
 ENTRY(glDisable),
 {"glTexEnvi",(uintptr_t)&diag_env},
 {"glAlphaFunc",(uintptr_t)&ss_glAlphaFunc},
 {"glClear",(uintptr_t)&diag_clear},
 {"glGetError",(uintptr_t)&ss_glGetError},
 {"glMultMatrixf",(uintptr_t)&diag_mult},
 ENTRY(glColor4ub),
 {"glCompressedTexImage2D",(uintptr_t)&ss_glCompressedTexImage2D},
 ENTRY(glLoadIdentity),
 {"glClearColor",(uintptr_t)&ss_glClearColor},
 ENTRY(glReadPixels),
 ENTRY(glShadeModel),
 ENTRY(glBlendFunc),
 {"glBindTexture",(uintptr_t)&diag_bind},
 {"glTranslatef",(uintptr_t)&ss_glTranslatef},
 ENTRY(glDeleteTextures),
 {"glDisableClientState",(uintptr_t)&ss_glDisableClientState},
 {"glFrustumf",(uintptr_t)&ss_glFrustumf},
 ENTRY(glPixelStorei),
 ENTRY(glGetIntegerv),
 {"glPointSizePointerOES",(uintptr_t)&ss_glPointSizePointerOES},
 {"glPointSize",(uintptr_t)&ss_glPointSize},
 {"glScalef",(uintptr_t)&diag_scale},
 {"glDrawElements",(uintptr_t)&ss_glDrawElements},
 {"glColor4f",(uintptr_t)&ss_glColor4f},
 {"glOrthof",(uintptr_t)&ss_glOrthof},
 {"glTexImage2D",(uintptr_t)&ss_glTexImage2D},
 {"glRotatef",(uintptr_t)&ss_glRotatef},
 ENTRY(glDepthFunc),
 {"glDrawArrays",(uintptr_t)&ss_glDrawArrays},
 {"glClearDepthf",(uintptr_t)&ss_glClearDepthf},
 ENTRY(glScissor),
 ENTRY(glPushMatrix),
 ENTRY(glGetString),
 {"glVertexPointer",(uintptr_t)&diag_vertex},
 ENTRY(glPopMatrix),
 {"glViewport",(uintptr_t)&ss_glViewport},
 ENTRY(glGetFloatv),
 ENTRY(glColorPointer),
 ENTRY(glTexParameteri),
 {"glGenTextures",(uintptr_t)&ss_glGenTextures},
 {"pthread_mutex_init", (uintptr_t)&ss_mutex_init},
 {"pthread_mutex_destroy", (uintptr_t)&ss_mutex_destroy},
 {"pthread_mutex_lock", (uintptr_t)&ss_mutex_lock},
 {"pthread_mutex_trylock", (uintptr_t)&ss_mutex_trylock},
 {"pthread_mutex_unlock", (uintptr_t)&ss_mutex_unlock},
 {"pthread_cond_init", (uintptr_t)&ss_cond_init},
 {"pthread_cond_destroy", (uintptr_t)&ss_cond_destroy},
 {"pthread_cond_signal", (uintptr_t)&ss_cond_signal},
 {"pthread_cond_broadcast", (uintptr_t)&ss_cond_broadcast},
 {"pthread_cond_wait", (uintptr_t)&ss_cond_wait},
 {"pthread_cond_timedwait", (uintptr_t)&ss_cond_timedwait},
 {"pthread_create", (uintptr_t)&ss_thread_create},
 ENTRY(pthread_self),
 ENTRY(pthread_key_create),
 ENTRY(pthread_key_delete),
 ENTRY(pthread_getspecific),
 ENTRY(pthread_setspecific),
 ENTRY(pthread_getschedparam),
 ENTRY(pthread_setschedparam),
 ENTRY(malloc),
 ENTRY(calloc),
 ENTRY(realloc),
 ENTRY(free),
 ENTRY(memcpy),
 ENTRY(memmove),
 ENTRY(memset),
 ENTRY(memcmp),
 ENTRY(memchr),
 ENTRY(strlen),
 ENTRY(strcmp),
 ENTRY(strncmp),
 ENTRY(strcpy),
 ENTRY(strncpy),
 ENTRY(strcat),
 ENTRY(strncat),
 ENTRY(strchr),
 ENTRY(strrchr),
 ENTRY(strstr),
 ENTRY(tolower),
 ENTRY(toupper),
 ENTRY(isdigit),
 ENTRY(atoi),
 ENTRY(strtol),
 ENTRY(strdup),
 ENTRY(qsort),
 ENTRY(bsearch),
 ENTRY(strtok),
 {"sqrt", (uintptr_t)&ss_sqrt},
 {"sqrtf", (uintptr_t)&ss_sqrtf},
 {"floor", (uintptr_t)&ss_floor},
 {"floorf", (uintptr_t)&ss_floorf},
 {"ceil", (uintptr_t)&ss_ceil},
 {"ceilf", (uintptr_t)&ss_ceilf},
 {"sin", (uintptr_t)&ss_sin},
 {"sinf", (uintptr_t)&ss_sinf},
 {"cos", (uintptr_t)&ss_cos},
 {"cosf", (uintptr_t)&ss_cosf},
 {"tanf", (uintptr_t)&ss_tanf},
 {"acosf", (uintptr_t)&ss_acosf},
 {"asinf", (uintptr_t)&ss_asinf},
 {"atan2f", (uintptr_t)&ss_atan2f},
 {"pow", (uintptr_t)&ss_pow},
 {"powf", (uintptr_t)&ss_powf},
 {"expf", (uintptr_t)&ss_expf},
 {"log", (uintptr_t)&ss_log},
 {"logf", (uintptr_t)&ss_logf},
 {"fmod", (uintptr_t)&ss_fmod},
 {"fmodf", (uintptr_t)&ss_fmodf},
 {"fmaxf", (uintptr_t)&ss_fmaxf},
 {"round", (uintptr_t)&ss_round},
 {"roundf", (uintptr_t)&ss_roundf},
 {"__aeabi_fadd", (uintptr_t)&ss_fadd},
 {"__aeabi_f2lz", (uintptr_t)&ss_f2lz},
 {"__aeabi_fdiv", (uintptr_t)&ss_fdiv},
 {"__aeabi_fcmpge", (uintptr_t)&ss_fcmpge},
 {"__aeabi_l2f", (uintptr_t)&ss_l2f},
 {"__aeabi_f2ulz", (uintptr_t)&ss_f2ulz},
 {"__aeabi_dcmpun", (uintptr_t)&ss_dcmpun},
 {"__aeabi_dcmpgt", (uintptr_t)&ss_dcmpgt},
 {"__aeabi_ul2f", (uintptr_t)&ss_ul2f},
 {"__aeabi_dcmpeq", (uintptr_t)&ss_dcmpeq},
 {"__aeabi_uidiv", (uintptr_t)&ss_uidiv},
 {"__aeabi_ui2d", (uintptr_t)&ss_ui2d},
 {"__aeabi_dcmple", (uintptr_t)&ss_dcmple},
 {"__aeabi_fcmplt", (uintptr_t)&ss_fcmplt},
 {"__aeabi_d2ulz", (uintptr_t)&ss_d2ulz},
 {"__aeabi_i2d", (uintptr_t)&ss_i2d},
 ENTRY(__aeabi_uidivmod),
 {"__aeabi_fmul", (uintptr_t)&ss_fmul},
 {"__aeabi_d2uiz", (uintptr_t)&ss_d2uiz},
 {"__aeabi_fcmpeq", (uintptr_t)&ss_fcmpeq},
 {"__aeabi_d2iz", (uintptr_t)&ss_d2iz},
 {"__aeabi_d2lz", (uintptr_t)&ss_d2lz},
 {"__aeabi_dcmpge", (uintptr_t)&ss_dcmpge},
 ENTRY(__aeabi_ldivmod),
 {"__aeabi_d2f", (uintptr_t)&ss_d2f},
 {"__aeabi_l2d", (uintptr_t)&ss_l2d},
 {"__aeabi_fcmpun", (uintptr_t)&ss_fcmpun},
 {"__aeabi_dmul", (uintptr_t)&ss_dmul},
 {"__aeabi_dcmplt", (uintptr_t)&ss_dcmplt},
 {"__aeabi_f2d", (uintptr_t)&ss_f2d},
 {"__aeabi_ul2d", (uintptr_t)&ss_ul2d},
 {"__aeabi_fcmple", (uintptr_t)&ss_fcmple},
 ENTRY(__aeabi_idivmod),
 {"__aeabi_fsub", (uintptr_t)&ss_fsub},
 {"__aeabi_ddiv", (uintptr_t)&ss_ddiv},
 {"__aeabi_ui2f", (uintptr_t)&ss_ui2f},
 {"__aeabi_i2f", (uintptr_t)&ss_i2f},
 {"__aeabi_idiv", (uintptr_t)&ss_idiv},
 {"__aeabi_dadd", (uintptr_t)&ss_dadd},
 {"__aeabi_fcmpgt", (uintptr_t)&ss_fcmpgt},
 {"__aeabi_dsub", (uintptr_t)&ss_dsub},
 {"__aeabi_f2iz", (uintptr_t)&ss_f2iz},
 ENTRY(zError),
 ENTRY(inflateReset),
 ENTRY(inflateEnd),
 ENTRY(gzopen),
 ENTRY(gzclose),
 ENTRY(deflate),
 ENTRY(deflateInit_),
 ENTRY(inflateInit2_),
 ENTRY(inflate),
 ENTRY(crc32),
 ENTRY(deflateEnd),
 ENTRY(deflateReset),
 ENTRY(inflateInit_),
 ENTRY(deflateInit2_),
 ENTRY(gzread),
 ENTRY(uncompress),
 ENTRY(close),
 {"read",(uintptr_t)&ss_trace_read},
 ENTRY(write),
 {"lseek",(uintptr_t)&ss_trace_lseek},
 {"fclose",(uintptr_t)&ss_fclose},
 {"fread",(uintptr_t)&ss_fread},
 {"fwrite",(uintptr_t)&ss_fwrite},
 {"fseek",(uintptr_t)&ss_fseek},
 {"ftell",(uintptr_t)&ss_ftell},
 {"rewind",(uintptr_t)&ss_rewind},
 {"fflush",(uintptr_t)&ss_fflush},
 {"fputc",(uintptr_t)&ss_fputc},
 {"fputs",(uintptr_t)&ss_fputs},
 ENTRY(printf),
 {"fprintf",(uintptr_t)&ss_fprintf},
 ENTRY(sprintf),
 ENTRY(snprintf),
 ENTRY(sscanf),
 ENTRY(vprintf),
 {"vfprintf",(uintptr_t)&ss_vfprintf},
 ENTRY(puts),
 ENTRY(perror),
 ENTRY(strerror),
 {"open", (uintptr_t)&ss_open},
 {"fopen", (uintptr_t)&ss_fopen},
 {"remove", (uintptr_t)&ss_remove},
 {"rename", (uintptr_t)&ss_rename},
 {"__android_log_print", (uintptr_t)&ss_logprint},
 {"bzero", (uintptr_t)&ss_bzero},
 {"sleep", (uintptr_t)&ss_sleep},
 {"usleep", (uintptr_t)&ss_usleep},
 {"strtod", (uintptr_t)&ss_strtod},

};
/* Restricted dynamic lookup: no loading arbitrary files or executing constructors. */
static int self_handle;
static pthread_key_t dl_key; static pthread_once_t dl_once=PTHREAD_ONCE_INIT; static int dl_key_ok;
static void dl_init(void){dl_key_ok=!pthread_key_create(&dl_key,NULL);}
static void dl_set(const char *e){pthread_once(&dl_once,dl_init);if(dl_key_ok)pthread_setspecific(dl_key,e);}
static const char *dl_get(void){pthread_once(&dl_once,dl_init);return dl_key_ok?pthread_getspecific(dl_key):NULL;}
static void *ss_dlopen(const char *name,int flags){(void)flags;dl_set(NULL);if(!name||!strcmp(name,"libspellsword.so"))return &self_handle;dl_set("library not supported");return NULL;}
static void *ss_dlsym(void *handle,const char *name){dl_set(NULL);if((handle!=&self_handle&&handle!=NULL)||!name){dl_set("invalid handle or name");return NULL;}for(unsigned i=0;i<sizeof(bindings)/sizeof(bindings[0]);i++)if(!strcmp(name,bindings[i].name))return (void*)bindings[i].addr;uintptr_t a=so_symbol(&mod,name);if(a)return (void*)a;dl_set("symbol not found");return NULL;}
static int ss_dlclose(void *handle){dl_set(NULL);if(handle==&self_handle)return 0;dl_set("invalid handle");return -1;}
static char *ss_dlerror(void){const char *e=dl_get();dl_set(NULL);return (char*)e;}
static int resolve_subset(void) {
 unsigned bound=0, pending=0, external=0;
 unsigned by_type[256]={0};
 unsigned total=mod.num_reldyn+mod.num_relplt;
 for(unsigned i=0;i<total;i++) {
  Elf32_Rel *r=i<mod.num_reldyn?mod.reldyn+i:mod.relplt+i-mod.num_reldyn;
  unsigned type=ELF32_R_TYPE(r->r_info);
  if(type!=R_ARM_JUMP_SLOT && type!=R_ARM_GLOB_DAT && type!=R_ARM_ABS32) continue;
  Elf32_Sym *sym=mod.dynsym+ELF32_R_SYM(r->r_info);
  if(sym->st_shndx!=SHN_UNDEF) continue;
  external++;
  const char *name=mod.dynstr+sym->st_name;
  uintptr_t addr=0;
  if(ELF32_ST_TYPE(sym->st_info)==STT_FUNC || (ELF32_ST_TYPE(sym->st_info)==STT_OBJECT && type==R_ARM_GLOB_DAT && (!strcmp(name,"__stack_chk_guard") || !strcmp(name,"__page_size") || !strcmp(name,"environ") || !strcmp(name,"__sF"))))
   for(unsigned j=0;j<sizeof(bindings)/sizeof(bindings[0]);j++)
    if(!strcmp(name,bindings[j].name)){addr=bindings[j].addr;break;}
  volatile uintptr_t *slot=(volatile uintptr_t *)(mod.load_addr+r->r_offset);
  if(!addr){pending++;report("PENDING %s type=%u slot=%08x",name,type,(unsigned)(uintptr_t)slot);continue;}
  uintptr_t addend=type==R_ARM_ABS32?*slot:0;
  if(addend!=0){report("Unexpected ABS32 addend %s",name);return 0;}
  uintptr_t expected=addr+addend;
  *slot=expected;
  if(*slot!=expected){report("WRITE FAILED %s",name);return 0;}
  bound++;by_type[type]++;report("BOUND %s type=%u slot=%08x target=%08x",name,type,(unsigned)(uintptr_t)slot,(unsigned)addr);
 }
 report("SUMMARY external=%u bound=%u pending=%u",external,bound,pending);
 report("TYPES ABS32=%u GLOB_DAT=%u JUMP_SLOT=%u",by_type[2],by_type[21],by_type[22]);
 return external==298 && bound==298 && pending==0 && by_type[2]==6 && by_type[21]==6 && by_type[22]==286;
}


static uintptr_t resolved(const char *name) {
 for(unsigned i=0;i<mod.num_relplt;i++) {
  Elf32_Rel *r=mod.relplt+i;
  if(!strcmp(name,mod.dynstr+mod.dynsym[ELF32_R_SYM(r->r_info)].st_name))
   return *(volatile uintptr_t *)(mod.load_addr+r->r_offset);
 }
 return 0;
}
typedef float (__attribute__((pcs("aapcs")))*ff2)(float,float);
typedef double (__attribute__((pcs("aapcs")))*dd2)(double,double);
typedef float (__attribute__((pcs("aapcs")))*ff1)(float);
typedef int (__attribute__((pcs("aapcs")))*cmpf)(float,float);
typedef int (__attribute__((pcs("aapcs")))*ii1)(float);
static uint32_t tm,tc;
static pthread_key_t tk;
static int worker_done,worker_ok;
static void *thread_worker(void *arg){
 int (*lock)(void*)=(void*)resolved("pthread_mutex_lock");
 int (*unlock)(void*)=(void*)resolved("pthread_mutex_unlock");
 int (*set)(pthread_key_t,const void*)=(void*)resolved("pthread_setspecific");
 void *(*get)(pthread_key_t)=(void*)resolved("pthread_getspecific");
 if(lock(&tm))return NULL;
 worker_ok=!set(tk,arg)&&get(tk)==arg;
 worker_done=1;
 ((int(*)(void*))resolved("pthread_cond_signal"))(&tc);
 unlock(&tm);return NULL;
}
static int thread_selftest(void){
 report("BEGIN SELFTEST pthread");
 struct {uint32_t before,m,after;} guard={0x12345678,0,0xabcdef01};
 int (*lock)(void*)=(void*)resolved("pthread_mutex_lock");
 int (*unlock)(void*)=(void*)resolved("pthread_mutex_unlock");
 int (*destroy)(void*)=(void*)resolved("pthread_mutex_destroy");
 int (*trylock)(void*)=(void*)resolved("pthread_mutex_trylock");
 int ok=!lock(&guard.m)&&trylock(&guard.m)==EBUSY&&!unlock(&guard.m)&&!destroy(&guard.m)&&guard.before==0x12345678&&guard.after==0xabcdef01;
 report("SELFTEST mutex/guard=%s",ok?"PASS":"FAIL");if(!ok)return 0;
 if(((int(*)(void*,const void*))resolved("pthread_mutex_init"))(&tm,NULL)||((int(*)(void*,const void*))resolved("pthread_cond_init"))(&tc,NULL))return 0;
 if(((int(*)(pthread_key_t*,void(*)(void*)))resolved("pthread_key_create"))(&tk,NULL))return 0;
 pthread_t t;int marker=7;
 if(lock(&tm))return 0;
 int r=((int(*)(pthread_t*,const void*,void*(*)(void*),void*))resolved("pthread_create"))(&t,NULL,thread_worker,&marker);
 if(r){unlock(&tm);report("pthread_create rc=%d",r);return 0;}
 struct timeval now;gettimeofday(&now,NULL);int32_t deadline[2]={(int32_t)now.tv_sec+5,(int32_t)now.tv_usec*1000};
 while(!worker_done){r=((int(*)(void*,void*,const int32_t*))resolved("pthread_cond_timedwait"))(&tc,&tm,deadline);if(r)break;}
 ok=!r&&worker_done&&worker_ok&&((void*(*)(pthread_key_t))resolved("pthread_getspecific"))(tk)==NULL;
 unlock(&tm);if(!ok){report("SELFTEST thread/TLS/condition=FAIL rc=%d",r);return 0;}
 ok=!pthread_join(t,NULL)&&!((int(*)(pthread_key_t))resolved("pthread_key_delete"))(tk)&&!((int(*)(void*))resolved("pthread_cond_destroy"))(&tc)&&!destroy(&tm);
 report("SELFTEST thread/TLS/condition=%s",ok?"PASS":"FAIL");return ok;
}
static int abi_extended_selftest(void){
 unsigned passed=0;
 #define ABI_CHECK(name,expr) do { if(!(expr)){report("AUDIT ABI FAIL %s",name);return 0;} passed++; }while(0)
 ABI_CHECK("__aeabi_fadd", ((float (__attribute__((pcs("aapcs")))*)(float,float))resolved("__aeabi_fadd"))(6,2)==8);
 ABI_CHECK("__aeabi_f2lz", ((int64_t (__attribute__((pcs("aapcs")))*)(float))resolved("__aeabi_f2lz"))(4294967296LL)==4294967296LL);
 ABI_CHECK("__aeabi_fdiv", ((float (__attribute__((pcs("aapcs")))*)(float,float))resolved("__aeabi_fdiv"))(6,2)==3);
 ABI_CHECK("__aeabi_fcmpge", ((int (__attribute__((pcs("aapcs")))*)(float,float))resolved("__aeabi_fcmpge"))(6,2)==1);
 ABI_CHECK("__aeabi_l2f", ((float (__attribute__((pcs("aapcs")))*)(int64_t))resolved("__aeabi_l2f"))(4294967296LL)==4294967296LL);
 ABI_CHECK("__aeabi_f2ulz", ((uint64_t (__attribute__((pcs("aapcs")))*)(float))resolved("__aeabi_f2ulz"))(4294967296LL)==4294967296LL);
 ABI_CHECK("__aeabi_dcmpun", ((int (__attribute__((pcs("aapcs")))*)(double,double))resolved("__aeabi_dcmpun"))(6,2)==0);
 ABI_CHECK("__aeabi_dcmpgt", ((int (__attribute__((pcs("aapcs")))*)(double,double))resolved("__aeabi_dcmpgt"))(6,2)==1);
 ABI_CHECK("__aeabi_ul2f", ((float (__attribute__((pcs("aapcs")))*)(uint64_t))resolved("__aeabi_ul2f"))(4294967296LL)==4294967296LL);
 ABI_CHECK("__aeabi_dcmpeq", ((int (__attribute__((pcs("aapcs")))*)(double,double))resolved("__aeabi_dcmpeq"))(6,2)==0);
 ABI_CHECK("__aeabi_uidiv", ((unsigned (__attribute__((pcs("aapcs")))*)(unsigned,unsigned))resolved("__aeabi_uidiv"))(6,2)==3);
 ABI_CHECK("__aeabi_ui2d", ((double (__attribute__((pcs("aapcs")))*)(unsigned))resolved("__aeabi_ui2d"))(6)==6);
 ABI_CHECK("__aeabi_dcmple", ((int (__attribute__((pcs("aapcs")))*)(double,double))resolved("__aeabi_dcmple"))(6,2)==0);
 ABI_CHECK("__aeabi_fcmplt", ((int (__attribute__((pcs("aapcs")))*)(float,float))resolved("__aeabi_fcmplt"))(6,2)==0);
 ABI_CHECK("__aeabi_d2ulz", ((uint64_t (__attribute__((pcs("aapcs")))*)(double))resolved("__aeabi_d2ulz"))(4294967296LL)==4294967296LL);
 ABI_CHECK("__aeabi_i2d", ((double (__attribute__((pcs("aapcs")))*)(int))resolved("__aeabi_i2d"))(6)==6);
 ABI_CHECK("__aeabi_fmul", ((float (__attribute__((pcs("aapcs")))*)(float,float))resolved("__aeabi_fmul"))(6,2)==12);
 ABI_CHECK("__aeabi_d2uiz", ((unsigned (__attribute__((pcs("aapcs")))*)(double))resolved("__aeabi_d2uiz"))(6)==6);
 ABI_CHECK("__aeabi_fcmpeq", ((int (__attribute__((pcs("aapcs")))*)(float,float))resolved("__aeabi_fcmpeq"))(6,2)==0);
 ABI_CHECK("__aeabi_d2iz", ((int (__attribute__((pcs("aapcs")))*)(double))resolved("__aeabi_d2iz"))(6)==6);
 ABI_CHECK("__aeabi_d2lz", ((int64_t (__attribute__((pcs("aapcs")))*)(double))resolved("__aeabi_d2lz"))(4294967296LL)==4294967296LL);
 ABI_CHECK("__aeabi_dcmpge", ((int (__attribute__((pcs("aapcs")))*)(double,double))resolved("__aeabi_dcmpge"))(6,2)==1);
 ABI_CHECK("__aeabi_d2f", ((float (__attribute__((pcs("aapcs")))*)(double))resolved("__aeabi_d2f"))(6)==6);
 ABI_CHECK("__aeabi_l2d", ((double (__attribute__((pcs("aapcs")))*)(int64_t))resolved("__aeabi_l2d"))(4294967296LL)==4294967296LL);
 ABI_CHECK("__aeabi_fcmpun", ((int (__attribute__((pcs("aapcs")))*)(float,float))resolved("__aeabi_fcmpun"))(6,2)==0);
 ABI_CHECK("__aeabi_dmul", ((double (__attribute__((pcs("aapcs")))*)(double,double))resolved("__aeabi_dmul"))(6,2)==12);
 ABI_CHECK("__aeabi_dcmplt", ((int (__attribute__((pcs("aapcs")))*)(double,double))resolved("__aeabi_dcmplt"))(6,2)==0);
 ABI_CHECK("__aeabi_f2d", ((double (__attribute__((pcs("aapcs")))*)(float))resolved("__aeabi_f2d"))(6)==6);
 ABI_CHECK("__aeabi_ul2d", ((double (__attribute__((pcs("aapcs")))*)(uint64_t))resolved("__aeabi_ul2d"))(4294967296LL)==4294967296LL);
 ABI_CHECK("__aeabi_fcmple", ((int (__attribute__((pcs("aapcs")))*)(float,float))resolved("__aeabi_fcmple"))(6,2)==0);
 ABI_CHECK("__aeabi_fsub", ((float (__attribute__((pcs("aapcs")))*)(float,float))resolved("__aeabi_fsub"))(6,2)==4);
 ABI_CHECK("__aeabi_ddiv", ((double (__attribute__((pcs("aapcs")))*)(double,double))resolved("__aeabi_ddiv"))(6,2)==3);
 ABI_CHECK("__aeabi_ui2f", ((float (__attribute__((pcs("aapcs")))*)(unsigned))resolved("__aeabi_ui2f"))(6)==6);
 ABI_CHECK("__aeabi_i2f", ((float (__attribute__((pcs("aapcs")))*)(int))resolved("__aeabi_i2f"))(6)==6);
 ABI_CHECK("__aeabi_idiv", ((int (__attribute__((pcs("aapcs")))*)(int,int))resolved("__aeabi_idiv"))(6,2)==3);
 ABI_CHECK("__aeabi_dadd", ((double (__attribute__((pcs("aapcs")))*)(double,double))resolved("__aeabi_dadd"))(6,2)==8);
 ABI_CHECK("__aeabi_fcmpgt", ((int (__attribute__((pcs("aapcs")))*)(float,float))resolved("__aeabi_fcmpgt"))(6,2)==1);
 ABI_CHECK("__aeabi_dsub", ((double (__attribute__((pcs("aapcs")))*)(double,double))resolved("__aeabi_dsub"))(6,2)==4);
 ABI_CHECK("__aeabi_f2iz", ((int (__attribute__((pcs("aapcs")))*)(float))resolved("__aeabi_f2iz"))(6)==6);
 char buf[128];
 int (*fmt)(char*,size_t,const char*,...)=(void*)resolved("snprintf");
 int n=fmt(buf,sizeof(buf),"%d %.2f %lld %s",-7,2.5,4294967297LL,"ok");
 ABI_CHECK("variadic snprintf",n==strlen("-7 2.50 4294967297 ok")&&!strcmp(buf,"-7 2.50 4294967297 ok"));
 report("AUDIT ABI scalar/variadic cases=%u PASS",passed);
 #undef ABI_CHECK
 return 1;
}
extern int ss_div_probe(uintptr_t target,const uint32_t *args,uint32_t *out);
static int abi_register_selftest(void){
 const char *names[]={"__aeabi_uidivmod","__aeabi_idivmod","__aeabi_ldivmod"};
 const uint32_t args[3][4]={{100,7,0,0},{(uint32_t)-100,7,0,0},{5,2,3,0}};
 const uint32_t expected[3][4]={{14,2,0,0},{(uint32_t)-14,(uint32_t)-2,0,0},{0xaaaaaaac,0,1,0}};
 for(unsigned i=0;i<3;i++){
  uint32_t out[4]={0}; uintptr_t target=(uintptr_t)resolved(names[i]);
  int regs=target && ss_div_probe(target,args[i],out);
  int ok=regs && !memcmp(out,expected[i],(i==2?4:2)*sizeof(uint32_t));
  report("AUDIT divmod %s regs=%d result=%08x/%08x/%08x/%08x %s",names[i],regs,out[0],out[1],out[2],out[3],ok?"PASS":"FAIL");
  if(!ok)return 0;
 }
 report("AUDIT ARM/VFP callee-saved and stack probes=3 PASS");
 return 1;
}
static int zlib_layout_audit(void){
 const size_t offsets[]={offsetof(z_stream,next_in),offsetof(z_stream,avail_in),offsetof(z_stream,total_in),offsetof(z_stream,next_out),offsetof(z_stream,avail_out),offsetof(z_stream,total_out),offsetof(z_stream,msg),offsetof(z_stream,state),offsetof(z_stream,zalloc),offsetof(z_stream,zfree),offsetof(z_stream,opaque),offsetof(z_stream,data_type),offsetof(z_stream,adler),offsetof(z_stream,reserved)};
 int ok=sizeof(z_stream)==56;
 for(unsigned i=0;i<14;i++)if(offsets[i]!=i*4)ok=0;
 report("AUDIT zlib 32-bit layout size=%u fields=14 %s",(unsigned)sizeof(z_stream),ok?"PASS":"FAIL");
 return ok;
}
static int selftest(void) {
 volatile float a=2.5f,b=4.0f;
 volatile double x=9.0,y=2.0;
 int ok=((ff2)resolved("__aeabi_fadd"))(a,b)==6.5f &&
        ((dd2)resolved("__aeabi_ddiv"))(x,y)==4.5 &&
        ((ff2)resolved("powf"))(a,b)>39.06f &&
        ((ff1)resolved("sqrtf"))(b)==2.0f &&
        ((cmpf)resolved("__aeabi_fcmplt"))(a,b)==1 &&
        ((ii1)resolved("__aeabi_f2iz"))(a)==2;
 report("SELFTEST math/ABI=%s",ok?"PASS":"FAIL"); if(!ok)return 0;
 const unsigned char input[]="SpellSword compression test";
 unsigned char compressed[128],output[128];
 z_stream st={0};
 int (*init)(z_streamp,int,const char*,int)=(void*)resolved("deflateInit_");
 int (*step)(z_streamp,int)=(void*)resolved("deflate");
 int (*end)(z_streamp)=(void*)resolved("deflateEnd");
 int (*unc)(Bytef*,uLongf*,const Bytef*,uLong)=(void*)resolved("uncompress");
 uLong (*crc)(uLong,const Bytef*,uInt)=(void*)resolved("crc32");
 int rc=init(&st,Z_DEFAULT_COMPRESSION,ZLIB_VERSION,sizeof(st));
 report("SELFTEST zlib version=%s stream_size=%u init=%d",zlibVersion(),(unsigned)sizeof(st),rc);
 if(rc!=Z_OK)return 0;
 st.next_in=(Bytef*)input;st.avail_in=sizeof(input);st.next_out=compressed;st.avail_out=sizeof(compressed);
 rc=step(&st,Z_FINISH);uLong len=st.total_out;int er=end(&st);
 uLongf outlen=sizeof(output);
 ok=rc==Z_STREAM_END && er==Z_OK && unc(output,&outlen,compressed,len)==Z_OK && outlen==sizeof(input) && !memcmp(input,output,sizeof(input)) && crc(0,(const Bytef*)"123456789",9)==0xcbf43926UL;
 report("SELFTEST compression/CRC=%s",ok?"PASS":"FAIL");return ok;
}


static int std_stream_selftest(void){
 uintptr_t base=*(uintptr_t*)(mod.load_addr+0x6071fcu);
 if(base!=(uintptr_t)ss_stdio.stream)return 0;
 FILE *in=(FILE*)base,*out=(FILE*)(base+84),*err=(FILE*)(base+168);
 int (*pf)(FILE*,const char*,...)=(void*)resolved("fprintf");
 int (*fl)(FILE*)=(void*)resolved("fflush");
 int (*cl)(FILE*)=(void*)resolved("fclose");
 int (*ps)(const char*,FILE*)=(void*)resolved("fputs");
 int ok=ss_native_stream(in)==stdin&&ss_native_stream(out)==logfile&&ss_native_stream(err)==logfile;
 ok=ok&&pf(out,"STDOUT probe %d\n",37)==16&&ps("STDERR probe\n",err)>=0&&fl(err)==0;
 ok=ok&&cl(out)==EOF&&ss_native_stream((FILE*)(base+1))==NULL;
 ok=ok&&ss_stdio.before==0x12345678&&ss_stdio.after==0x87654321&&ss_stdio.stream[0].fd==0&&ss_stdio.stream[1].fd==1&&ss_stdio.stream[2].fd==2;
 report("SELFTEST Bionic standard streams stride=84 routing/guards=%s",ok?"PASS":"FAIL");return ok;
}

static int file_selftest(void) {
 int (*op)(const char*,int,...)=(void*)resolved("open");
 int (*cl)(int)=(void*)resolved("close");
 ssize_t (*rd)(int,void*,size_t)=(void*)resolved("read");
 ssize_t (*wr)(int,const void*,size_t)=(void*)resolved("write");
 off_t (*sk)(int,off_t,int)=(void*)resolved("lseek");
 unsigned char buf[8]={0}; int fd=op("game.apk",0);
 int ok=fd>=0; if(ok){ok=rd(fd,buf,4)==4&&!memcmp(buf,"PK\003\004",4)&&sk(fd,0,SEEK_END)==18778121;cl(fd);}
 report("SELFTEST APK read/seek=%s",ok?"PASS":"FAIL"); if(!ok)return 0;
 fd=op("dev03d-test.tmp",2|64|128,0600); if(fd<0){report("SELFTEST scratch open FAIL errno=%d",errno);return 0;}
 ok=wr(fd,"SSVITA",6)==6&&sk(fd,0,SEEK_SET)==0&&rd(fd,buf,6)==6&&!memcmp(buf,"SSVITA",6);
 if(cl(fd)!=0)ok=0; if(ss_remove("dev03d-test.tmp")!=0)ok=0;
 report("SELFTEST scratch write/read=%s",ok?"PASS":"FAIL"); if(!ok)return 0;
 fd=op("../game.apk",0); if(fd>=0){cl(fd);return 0;}
 FILE *(*fo)(const char*,const char*)=(void*)resolved("fopen");
 size_t (*fr)(void*,size_t,size_t,FILE*)=(void*)resolved("fread");
 int (*fc)(FILE*)=(void*)resolved("fclose");
 FILE *f=fo("game.apk","rb");ok=f!=NULL;if(f){ok=fr(buf,1,4,f)==4&&!memcmp(buf,"PK\003\004",4);if(fc(f))ok=0;}
 report("SELFTEST stdio/path=%s",ok?"PASS":"FAIL");return ok;
}
static int runtime_selftest(void){
 int ok=1; unsigned found=0;
 for(unsigned i=0;i<mod.num_reldyn;i++){
  Elf32_Rel *r=mod.reldyn+i; if(ELF32_R_TYPE(r->r_info)!=R_ARM_GLOB_DAT)continue;
  const char *n=mod.dynstr+mod.dynsym[ELF32_R_SYM(r->r_info)].st_name;
  uintptr_t want=0;
  if(!strcmp(n,"__stack_chk_guard"))want=(uintptr_t)&android_guard;
  if(!strcmp(n,"__page_size"))want=(uintptr_t)&android_page_size;
  if(!strcmp(n,"environ"))want=(uintptr_t)&android_environ;
  if(want){found++;ok &= *(uintptr_t*)(mod.load_addr+r->r_offset)==want;}
 }
 ok &= found==3 && android_page_size==4096 && android_environ[0]==NULL;
 report("SELFTEST runtime objects=%s",ok?"PASS":"FAIL");if(!ok)return 0;
 int32_t tv[4]={0x12345678,0,0,0x12345678};
 int (*gt)(int32_t*,void*)=(void*)resolved("gettimeofday");
 int *(*ep)(void)=(void*)resolved("__errno");
 typedef int (__attribute__((pcs("aapcs")))*signfn)(double);
 signfn sb=(signfn)resolved("__signbit");
 ok=!gt(tv+1,NULL)&&tv[1]>0&&tv[2]>=0&&tv[2]<1000000&&tv[0]==0x12345678&&tv[3]==0x12345678;
 ok &= ep()==&errno && sb(-1.0)==1 && sb(1.0)==0;
 report("SELFTEST time/errno/signbit=%s",ok?"PASS":"FAIL");if(!ok)return 0;
 void (*seed)(long)=(void*)resolved("srand48");long (*rnd)(void)=(void*)resolved("lrand48");
 seed(123);long a=rnd();seed(123);ok=a==rnd()&&a>=0;
 report("SELFTEST random=%s",ok?"PASS":"FAIL");return ok;
}

static int fini_trace, fini_a, fini_b;
static void fini_cb(void *p){fini_trace=fini_trace*10+(int)(uintptr_t)p;}
static void fini_plain(void){fini_trace=fini_trace*10+4;}


/* PREL31 is relative to the address of its own word, not the image base. */
static uintptr_t prel31(uintptr_t place,uint32_t word){
 int32_t delta=(int32_t)(word<<1)>>1;return place+(uintptr_t)delta;
}
static int unwind_metadata_selftest(void){
 uintptr_t base=mod.load_addr, start=base+0x5ffe88u,end=base+0x602ca8u,prev=0;
 unsigned cant=0,inl=0,ext=0;
 if(!mapped(start)||!mapped(end-4))return 0;
 for(uintptr_t p=start;p<end;p+=8){
  const uint32_t *w=(const uint32_t*)p;
  uintptr_t fn=prel31(p,w[0]);
  if((w[0]&0x80000000u)||fn<base||fn>=base+0x5ff620u||fn<=prev){report("Invalid exidx function at %08x",(unsigned)p);return 0;}
  prev=fn;
  if(w[1]==1)cant++;
  else if(w[1]&0x80000000u)inl++;
  else {uintptr_t q=prel31(p+4,w[1]);if(q<base+0x5ff620u||q>=start||(q&3)){report("Invalid extab reference at %08x",(unsigned)p);return 0;}ext++;}
 }
 int ok=cant==121&&inl==1280&&ext==75;
 report("SELFTEST ARM unwind metadata entries=%u cant=%u inline=%u extab=%u %s",cant+inl+ext,cant,inl,ext,ok?"PASS":"FAIL");
 return ok;
}
/* Native-only context test: never pass a Bionic jmp_buf to newlib. */
static jmp_buf native_context;
static __attribute__((noinline)) void native_jump(int value){longjmp(native_context,value);}
static int context_selftest(void){
 volatile int phase=0;
 int result=setjmp(native_context);
 if(result==0){phase=1;native_jump(37);}
 int ok=result==37&&phase==1;
 report("SELFTEST native context size=%u result=%d %s",(unsigned)sizeof(jmp_buf),result,ok?"PASS":"FAIL");
 return ok;
}
/* Diagnostic lookup only: not registered with the native unwinder. */
static uintptr_t game_exidx_lookup(uintptr_t pc){
 uintptr_t start=mod.load_addr+0x5ffe88u;
 unsigned lo=0,hi=1476;
 if(pc<mod.load_addr||pc>=mod.load_addr+0x5ff620u)return 0;
 while(lo<hi){unsigned mid=lo+(hi-lo)/2;uintptr_t p=start+mid*8;
  if(prel31(p,*(const uint32_t*)p)<=pc)lo=mid+1;else hi=mid;}
 return lo?start+(lo-1)*8:0;
}
static int exidx_lookup_selftest(void){
 uintptr_t start=mod.load_addr+0x5ffe88u;int ok=1;
 for(unsigned i=0;i<1476;i++){
  uintptr_t p=start+i*8,fn=prel31(p,*(const uint32_t*)p);
  if(game_exidx_lookup(fn)!=p)ok=0;
  if(i&&game_exidx_lookup(fn-1)!=p-8)ok=0;
 }
 if(game_exidx_lookup(mod.load_addr-1)||game_exidx_lookup(mod.load_addr+0x5ff620u))ok=0;
 report("SELFTEST game EXIDX lookup=%s (not registered)",ok?"PASS":"FAIL");return ok;
}


/* Experimental GNU EHABI lookup hook. Only enabled after metadata validation.
 * Native lookup is delegated to the SDK if available, otherwise linker bounds. */
extern const uint32_t __exidx_start[] __attribute__((weak));
extern const uint32_t __exidx_end[] __attribute__((weak));
extern uintptr_t __real___gnu_Unwind_Find_exidx(uintptr_t,int*) __attribute__((weak));
static int game_unwind_enabled;
static unsigned native_lookup_hits, game_lookup_hits;
uintptr_t __wrap___gnu_Unwind_Find_exidx(uintptr_t pc,int *count){
 if(!count)return 0;
 pc &= ~(uintptr_t)1;
 if(game_unwind_enabled && game_exidx_lookup(pc)){
  ++game_lookup_hits;*count=1476;return mod.load_addr+0x5ffe88u;
 }
 ++native_lookup_hits;
 report("UNWIND native lookup pc=%08x",(unsigned)pc);
 if(__real___gnu_Unwind_Find_exidx)return __real___gnu_Unwind_Find_exidx(pc,count);
 uintptr_t a=(uintptr_t)__exidx_start,b=(uintptr_t)__exidx_end;
 if(a && b>a && !((b-a)%8)){
  uintptr_t first=prel31(a,*(const uint32_t*)a);
  report("UNWIND native bounds first=%08x start=%08x end=%08x",(unsigned)first,(unsigned)a,(unsigned)b);
  if(pc>=first && pc<a){*count=(int)((b-a)/8);return a;}
 }
 *count=0;return 0;
}
static _Unwind_Reason_Code trace_probe(struct _Unwind_Context *ctx,void *arg){
 unsigned *n=arg;(void)ctx; ++*n;
 return *n>=3?_URC_END_OF_STACK:_URC_NO_REASON;
}
static __attribute__((noinline)) int unwind_integration_selftest(void){
 int count=0;uintptr_t start=mod.load_addr+0x5ffe88u;
 uintptr_t pc=prel31(start,*(const uint32_t*)start);
 game_unwind_enabled=1;
 uintptr_t table=__wrap___gnu_Unwind_Find_exidx(pc,&count);
 int ok=table==start&&count==1476&&game_lookup_hits==1;
 report("SELFTEST game EXIDX hook=%s count=%d (direct probe)",ok?"PASS":"FAIL",count);
 if(!ok)return 0;
 unsigned frames=0,before=native_lookup_hits;
 _Unwind_Reason_Code rc=_Unwind_Backtrace(trace_probe,&frames);
 report("SELFTEST native backtrace frames=%u rc=%d hook_hits=%u",frames,(int)rc,native_lookup_hits-before);
 report("UNWIND integration=%s",native_lookup_hits>before?"native hook observed; game execution untested":"native hook not observed; integration unproven");
 game_unwind_enabled=0;
 return frames>0;
}

/* Private context format, not Bionic's internal layout. Signal masks unsupported. */
typedef void (*ss_restore_fn)(void *,int);
static struct { uint32_t before[2]; uint32_t env[64]; uint32_t after[2]; } __attribute__((aligned(8))) ctx_guard;
static int android_context_selftest(void){
 memset(&ctx_guard,0xa5,sizeof(ctx_guard));
 /* Call the returns-twice declaration directly; verify the imported addresses. */
 if(resolved("setjmp")!=(uintptr_t)&ss_context_save || resolved("longjmp")!=(uintptr_t)&ss_context_restore || *(uintptr_t *)(mod.load_addr+0x60777cu)!=(uintptr_t)&ss_context_restore)return 0;
 volatile int phase=0;
 int value=ss_context_save(ctx_guard.env);
 if(value==0){phase=1;((ss_restore_fn)resolved("longjmp"))(ctx_guard.env,37);return 0;}
 if(value!=37||phase!=1)return 0;
 phase=0;
 value=ss_context_save(ctx_guard.env);
 if(value==0){phase=2;((ss_restore_fn)resolved("longjmp"))(ctx_guard.env,0);return 0;}
 int ok=value==1&&phase==2;
 for(unsigned i=0;i<2;i++)if(ctx_guard.before[i]!=0xa5a5a5a5u||ctx_guard.after[i]!=0xa5a5a5a5u)ok=0;
 for(unsigned i=26;i<64;i++)if(ctx_guard.env[i]!=0xa5a5a5a5u)ok=0;
 report("SELFTEST private Android context buffer=256 used=104 zero-return=%d guards=%s",value,ok?"PASS":"FAIL");return ok;
}

static int signal_selftest(void){
 typedef int (*fn_t)(int,const ss_sigaction32*,ss_sigaction32*);
 fn_t fn=(fn_t)resolved("sigaction");
 struct {uint32_t pre; ss_sigaction32 a; uint32_t post;} g={0x12345678,{0},0x87654321};
 ss_sigaction32 original={0}, next={1,0x20,0x10000001,0}, got={0};
 int ok=fn && fn(17,NULL,&original)==0;
 if(!ok)return 0;
 ok=fn(17,&next,&g.a)==0 && !memcmp(&g.a,&original,16);
 ok=ok && fn(17,NULL,&got)==0 && !memcmp(&got,&next,16);
 ok=ok && fn(17,&g.a,&g.a)==0 && !memcmp(&g.a,&next,16);
 ok=ok && fn(17,NULL,&got)==0 && !memcmp(&got,&original,16);
 errno=0; int rc=fn(9,NULL,&g.a);ok=ok&&rc==-1&&errno==EINVAL;
 errno=0; rc=fn(10,NULL,&g.a);ok=ok&&rc==-1&&errno==ENOSYS;
 ok=ok&&!memcmp(&g.a,&next,16)&&g.pre==0x12345678&&g.post==0x87654321;
 if(fn(17,&original,NULL)!=0)ok=0;
 report("SELFTEST virtual SIGCHLD layout=16 disposition/guards=%s (no delivery)",ok?"PASS":"FAIL");return ok;
}

static int fpclassify_selftest(void){
 typedef int (__attribute__((pcs("aapcs")))*class_fn)(double);
 class_fn fn=(class_fn)resolved("__fpclassifyd");
 static const uint64_t bits[]={0,UINT64_C(0x8000000000000000),1,UINT64_C(0x8000000000000001),UINT64_C(0x0010000000000000),UINT64_C(0xbff0000000000000),UINT64_C(0x7ff0000000000000),UINT64_C(0xfff0000000000000),UINT64_C(0x7ff8000000000001),UINT64_C(0x7ff0000000000001)};
 static const int expected[]={16,16,8,8,4,4,1,1,2,2};
 if(!fn)return 0;
 for(unsigned i=0;i<sizeof(expected)/sizeof(expected[0]);i++){
  double x;memcpy(&x,&bits[i],8);int got=fn(x);
  if(got!=expected[i]){report("SELFTEST Bionic fpclassify case=%u got=%d expected=%d FAIL",i,got,expected[i]);return 0;}
 }
 report("SELFTEST Bionic fpclassify cases=10 PASS");return 1;
}
static int termination_binding_selftest(void){
 int ok=resolved("abort")== (uintptr_t)&ss_abort && resolved("exit")== (uintptr_t)&ss_exit;
 report("SELFTEST termination binding=%s (not invoked)",ok?"PASS":"FAIL");return ok;
}

static int advanced_selftest(void){
 int (*fc)(int,int,...)=(void*)resolved("fcntl");int (*io)(int,unsigned long,...)=(void*)resolved("ioctl");
 int (*tr)(int,int32_t)=(void*)resolved("ftruncate");int (*sy)(int)=(void*)resolved("fsync");
 int fd=ss_open("dev03l-test.tmp",2|64|128,0600);if(fd<0){report("SELFTEST advanced scratch open failed errno=%d",errno);return 0;}
 int ok=write(fd,"SSVITA",6)==6 && fc(fd,1)==0 && fc(fd,2,0)==0;
 ok=ok&&fc(fd,999)==-1&&io(fd,0)==-1&&errno==ENOTTY;
 ok=ok&&tr(fd,3)==0&&sy(fd)==0&&lseek(fd,0,SEEK_END)==3&&lseek(fd,0,SEEK_SET)==0;
 char b[4]={0};ok=ok&&read(fd,b,4)==3&&!memcmp(b,"SSV",3);
 int c=close(fd),r=ss_remove("dev03l-test.tmp");ok=ok&&c==0&&r==0;
 report("SELFTEST advanced file services=%s",ok?"PASS":"FAIL");if(!ok)return 0;
 void *(*pw)(unsigned)=(void*)resolved("getpwuid");void *(*gr)(unsigned)=(void*)resolved("getgrgid");
 int (*pr)(int)=(void*)resolved("sched_get_priority_min");void *(*br)(intptr_t)=(void*)resolved("sbrk");
 ok=!pw(10000)&&errno==0&&!gr(10000)&&errno==0&&pr(0)==0&&pr(1)==1&&pr(2)==1&&pr(999)==-1&&errno==EINVAL;
 ok=ok&&br(0)==(void*)-1&&errno==ENOMEM&&br(4096)==(void*)-1&&errno==ENOMEM;
 report("SELFTEST restricted runtime services=%s",ok?"PASS":"FAIL");return ok;
}

static int network_selftest(void){
 uint32_t (*addr)(const char*)=(void*)resolved("inet_addr");
 char *(*ntoa)(uint32_t)=(void*)resolved("inet_ntoa");
 const char *(*ntop)(int,const void*,char*,unsigned)=(void*)resolved("inet_ntop");
 unsigned char expected[4]={192,0,2,7};uint32_t a=addr("192.0.2.7");char buf[16];
 int ok=!memcmp(&a,expected,4)&&addr("256.0.0.1")==UINT32_MAX&&addr("1.2.3")==UINT32_MAX;
 ok=ok&&ntop(2,&a,buf,sizeof(buf))&&!strcmp(buf,"192.0.2.7")&&!strcmp(ntoa(a),buf)&&!ntop(2,&a,buf,3);
 report("SELFTEST IPv4 conversion=%s",ok?"PASS":"FAIL");if(!ok)return 0;
 int (*sock)(int,int,int)=(void*)resolved("socket");int (*conn)(int,const void*,unsigned)=(void*)resolved("connect");
 int (*sendfn)(int,const void*,size_t,int)=(void*)resolved("send");int (*recvfn)(int,void*,size_t,int)=(void*)resolved("recv");
 int (*acc)(int,void*,unsigned*)=(void*)resolved("accept");void *(*host)(const char*)=(void*)resolved("gethostbyname");
 void *(*rev)(const void*,unsigned,int)=(void*)resolved("gethostbyaddr");int (*gai)(const char*,const char*,const void*,void**)=(void*)resolved("getaddrinfo");
 void (*fr)(void*)=(void*)resolved("freeaddrinfo");const char *(*err)(int)=(void*)resolved("gai_strerror");int (*sel)(int,void*,void*,void*,void*)=(void*)resolved("select");
 void *result=&a;unsigned len=4;char guard='X';
 ok=sock(2,1,0)==-1&&conn(-1,NULL,0)==-1&&sendfn(-1,&guard,1,0)==-1&&recvfn(-1,&guard,1,0)==-1&&guard=='X'&&acc(-1,NULL,&len)==-1&&len==4;
 ok=ok&&!host("example.invalid")&&!rev(&a,4,2)&&gai("example.invalid",NULL,NULL,&result)==2&&!result&&err(2)!=NULL&&sel(0,NULL,NULL,NULL,NULL)==-1;fr(NULL);
 report("SELFTEST offline network policy=%s",ok?"PASS":"FAIL");return ok;
}

static int system_selftest(void){
 int (*un)(ss_uts*)=(void*)resolved("uname");int (*pid)(void)=(void*)resolved("getpid");unsigned (*uid)(void)=(void*)resolved("getuid");
 int (*host)(char*,size_t)=(void*)resolved("gethostname");char *(*cwd)(char*,size_t)=(void*)resolved("getcwd");int (*cd)(const char*)=(void*)resolved("chdir");char *(*bn)(char*)=(void*)resolved("basename");ss_tm *(*gm)(const int32_t*)=(void*)resolved("gmtime");
 struct {ss_uts u;unsigned guard;} g={.guard=0x12345678};char buf[64],name[]="a/b/";int32_t t=0;
 int ok=!un(&g.u)&&g.guard==0x12345678&&!strcmp(g.u.machine,"armv7l")&&pid()==1&&uid()==10000;
 ok &= !host(buf,sizeof(buf))&&!strcmp(buf,"spellsword");ok &= cwd(buf,sizeof(buf))!=NULL&&!strcmp(buf,"/data/local/tmp/spellsword");ok &= !cd(".")&&cd("..")==-1&&!strcmp(bn(name),"b");
 ss_tm *tm=gm(&t);ok &= tm&&tm->year==70&&tm->mon==0&&tm->mday==1&&tm->wday==4&&tm->hour==0;
 report("SELFTEST system identity/path/time=%s",ok?"PASS":"FAIL");if(!ok)return 0;
 int (*fk)(void)=(void*)resolved("fork");int (*ex)(const char*,char*const[],char*const[])=(void*)resolved("execve");int (*wt)(int,int*,int,void*)=(void*)resolved("__wait4");int (*ki)(int,int)=(void*)resolved("kill");int (*sl)(const char*,const char*)=(void*)resolved("symlink");int (*rl)(const char*,char*,size_t)=(void*)resolved("readlink");int (*pi)(int*)=(void*)resolved("pipe");int (*du)(int,int)=(void*)resolved("dup2");
 int fds[2]={17,29},status=42;ok=fk()==-1&&ex("x",NULL,NULL)==-1&&wt(-1,&status,0,NULL)==-1&&status==42&&ki(1,0)==0&&ki(1,9)==-1&&sl("a","b")==-1&&rl("a",buf,sizeof(buf))==-1&&pi(fds)==-1&&fds[0]==17&&fds[1]==29&&du(1,2)==-1;
 report("SELFTEST unsupported process operations=%s",ok?"PASS":"FAIL");return ok;
}

static int lifecycle_selftest(void){
 void *(*map)(void*,size_t,int,int,int,int32_t)=(void*)resolved("mmap");int (*unmap)(void*,size_t)=(void*)resolved("munmap");
 unsigned char *p=map(NULL,5000,3,0x22,-1,0);if(p==(void*)-1)return 0;
 int ok=((uintptr_t)p%4096)==0;for(int i=0;i<8192;i++)if(p[i])ok=0;p[0]=17;p[4999]=29;ok &= p[0]==17&&p[4999]==29;
 ok &= unmap(p,4096)==-1;ok &= unmap(p,5000)==0;ok &= map(NULL,4096,3,0x32,-1,0)==(void*)-1;
 report("SELFTEST anonymous memory=%s",ok?"PASS":"FAIL");if(!ok)return 0;
 int (*reg)(void(*)(void*),void*,void*)=(void*)resolved("__cxa_atexit");void (*fin)(void*)=(void*)resolved("__cxa_finalize");int (*at)(void(*)(void))=(void*)resolved("atexit");
 ok=!reg(fini_cb,(void*)1,&fini_a)&&!reg(fini_cb,(void*)2,&fini_b)&&!reg(fini_cb,(void*)3,&fini_a)&&!at(fini_plain);
 fin(&fini_a);ok &= fini_trace==31;fin(&fini_a);ok &= fini_trace==31;fin(NULL);ok &= fini_trace==3142;fin(NULL);ok &= fini_trace==3142;
 report("SELFTEST finalization order=%s",ok?"PASS":"FAIL");return ok;
}

static int filesystem_selftest(void){
 struct {uint64_t before;ss_stat64 st;uint64_t after;} g={.before=0x12345678,.after=0x87654321};
 int (*st)(const char*,ss_stat64*)=(void*)resolved("stat");int (*fst)(int,ss_stat64*)=(void*)resolved("fstat");
 int (*lst)(const char*,ss_stat64*)=(void*)resolved("lstat");
 int ok=!st("game.apk",&g.st)&&g.st.size==18778121&&S_ISREG(g.st.mode)&&g.before==0x12345678&&g.after==0x87654321;
 int fd=ss_open("game.apk",0);if(fd<0)return 0;ok &= !fst(fd,&g.st)&&g.st.size==18778121;close(fd);
 ok &= !lst("game.apk",&g.st)&&g.st.size==18778121&&st("../game.apk",&g.st)==-1&&g.before==0x12345678&&g.after==0x87654321;
 report("SELFTEST stat/guard=%s",ok?"PASS":"FAIL");if(!ok)return 0;
 ss_dir *(*op)(const char*)=(void*)resolved("opendir");ss_dirent *(*rd)(ss_dir*)=(void*)resolved("readdir");int (*cl)(ss_dir*)=(void*)resolved("closedir");
 ss_dir *dir=op(".");if(!dir)return 0;int found=0;ss_dirent *e;while((e=rd(dir)))if(!strcmp(e->name,"game.apk"))found=1;
 ok=found&&!cl(dir);report("SELFTEST directory=%s",ok?"PASS":"FAIL");return ok;
}
static int dynamic_selftest(void){
 void *(*op)(const char*,int)=(void*)resolved("dlopen");void *(*sym)(void*,const char*)=(void*)resolved("dlsym");int (*cl)(void*)=(void*)resolved("dlclose");char *(*err)(void)=(void*)resolved("dlerror");
 void *h=op("libspellsword.so",2);int ok=h&&sym(h,"JNI_OnLoad")== (void*)so_symbol(&mod,"JNI_OnLoad")&&sym(h,"malloc")== (void*)resolved("malloc")&&!err();
 ok &= sym(h,"__ss_missing_test_symbol")==NULL&&err()!=NULL&&err()==NULL;ok &= !cl(h);ok &= op("unknown.so",2)==NULL&&err()!=NULL;
 report("SELFTEST dynamic lookup=%s",ok?"PASS":"FAIL");return ok;
}
/* Read-only audit: never invoke an original function. */
static int audit_runtime(void){
 unsigned checked=0;
 for(unsigned i=0;i<mod.num_reldyn+mod.num_relplt;i++){
  Elf32_Rel *r=i<mod.num_reldyn?mod.reldyn+i:mod.relplt+i-mod.num_reldyn;
  unsigned t=ELF32_R_TYPE(r->r_info);
  if(t!=R_ARM_ABS32&&t!=R_ARM_GLOB_DAT&&t!=R_ARM_JUMP_SLOT)continue;
  Elf32_Sym *sym=mod.dynsym+ELF32_R_SYM(r->r_info);
  if(sym->st_shndx!=SHN_UNDEF)continue;
  const char *name=mod.dynstr+sym->st_name; uintptr_t expected=0;
  for(unsigned j=0;j<sizeof(bindings)/sizeof(bindings[0]);j++)if(!strcmp(name,bindings[j].name)){expected=bindings[j].addr;break;}
  if(!expected||!mapped(mod.load_addr+r->r_offset)||*(volatile uintptr_t*)(mod.load_addr+r->r_offset)!=expected){report("AUDIT slot mismatch %s",name);return 0;} checked++;
 }
 report("AUDIT external readback=%u/298",checked); if(checked!=298)return 0;
 if(mod.num_init_array!=507||(uintptr_t)mod.init_array!=mod.load_addr+0x603000u||!mapped((uintptr_t)mod.init_array+2024))return 0;
 uint32_t normalized[507]; unsigned arm=0,thumb=0,skip=0;
 for(unsigned i=0;i<507;i++){
  uint32_t v=((const uint32_t*)mod.init_array)[i];
  if((i==0&&v==UINT32_MAX)||(i==506&&v==0)){normalized[i]=v;skip++;continue;}
  uintptr_t pc=v&~1u;
  if(pc<mod.text_base||pc-mod.text_base>=mod.text_size||(!(v&1)&& (v&3))){report("AUDIT invalid init index=%u value=%08x",i,v);return 0;}
  normalized[i]=v-mod.load_addr; if(v&1)thumb++;else arm++;
 }
 unsigned long crc=crc32(0,(const unsigned char*)normalized,sizeof(normalized));
 report("AUDIT init entries=507 ARM=%u Thumb=%u sentinels=%u CRC=%08lx",arm,thumb,skip,crc);
 int ok=arm==503&&thumb==2&&skip==2&&crc==0xfaa1490au;
 report("AUDIT init array=%s (not executed)",ok?"PASS":"FAIL");return ok;
}

static int test(void) {
 FILE *f=fopen(ROOT "libspellsword.so","rb"); if(!f){report("SO missing");return 0;}
 unsigned char h[52]; size_t n=fread(h,1,52,f); fseek(f,0,SEEK_END); long sz=ftell(f); fclose(f);
 if(n!=52 || memcmp(h,"\177ELF\1\1",6) || h[16]!=3 || h[18]!=40 || sz!=7264808){report("SO header/size mismatch");return 0;}
 report("BEGIN so_file_load at 0x98000000");
 int rc=so_file_load(&mod,ROOT "libspellsword.so",0x98000000); report("LOAD return=0x%08x",(unsigned)rc); if(rc!=0)return 0;
 report("text=%08x size=%u data segments=%d",(unsigned)mod.text_base,(unsigned)mod.text_size,mod.n_data);
 for(int i=0;i<mod.n_data;i++) report("data[%d]=%08x size=%u",i,(unsigned)mod.data_base[i],(unsigned)mod.data_size[i]);
 unsigned counts[256]={0}; uint32_t total=mod.num_reldyn+mod.num_relplt;
 report("relocations=%u",total); if(total!=183174)return 0;
 for(uint32_t i=0;i<total;i++){
 Elf32_Rel *r=i<mod.num_reldyn?mod.reldyn+i:mod.relplt+i-mod.num_reldyn;
 unsigned t=ELF32_R_TYPE(r->r_info); counts[t]++;
 if((t!=R_ARM_RELATIVE && t!=R_ARM_ABS32 && t!=R_ARM_GLOB_DAT && t!=R_ARM_JUMP_SLOT)||ELF32_R_SYM(r->r_info)>=mod.num_dynsym||!mapped(mod.load_addr+r->r_offset)){report("Invalid relocation %u type=%u",i,t);return 0;}
 }
 if(counts[R_ARM_RELATIVE]!=182876||counts[R_ARM_ABS32]!=6||counts[R_ARM_GLOB_DAT]!=6||counts[R_ARM_JUMP_SLOT]!=286)return 0;
 report("BEGIN so_relocate"); rc=so_relocate(&mod); report("RELOCATE return=%d",rc); if(rc)return 0;
 report("BEGIN complete symbol resolution"); if(!resolve_subset())return 0;
 report("BEGIN cache flush"); so_flush_caches(&mod); report("Cache flush returned");
 uintptr_t jni=so_symbol(&mod,"JNI_OnLoad"); report("JNI_OnLoad=%08x (not called)",(unsigned)jni); if(jni!=mod.load_addr+0x5228c8)return 0;
 if(!audit_runtime())return 0;
 if(aj_diagnostic && (!abi_extended_selftest() || !abi_register_selftest() || !zlib_layout_audit() || !selftest() || !file_selftest() || !std_stream_selftest() || !thread_selftest() || !runtime_selftest() || !filesystem_selftest() || !dynamic_selftest() || !lifecycle_selftest() || !system_selftest() || !network_selftest() || !advanced_selftest() || !unwind_metadata_selftest() || !termination_binding_selftest() || !context_selftest() || !exidx_lookup_selftest() || !unwind_integration_selftest() || !android_context_selftest() || !fpclassify_selftest() || !signal_selftest()))return 0;
 report("PASS: loader audit; optional selftests=%d",aj_diagnostic);return 1;
}

static int graphics_ready;
static GLuint texture;
static const GLfloat verts[]={-0.8f,-0.7f,0.8f,-0.7f,-0.8f,0.7f,0.8f,0.7f};
static const GLfloat uv[]={0,0,1,0,0,1,1,1};
static void scene(void){
 typedef void (__attribute__((pcs("aapcs"))) *color4)(GLfloat,GLfloat,GLfloat,GLfloat);
 ((color4)resolved("glClearColor"))(0.05f,0.10f,0.25f,1.0f);
 glClear(GL_COLOR_BUFFER_BIT);glMatrixMode(GL_PROJECTION);glLoadIdentity();glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,texture);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
 glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 glVertexPointer(2,GL_FLOAT,0,verts);glTexCoordPointer(2,GL_FLOAT,0,uv);
 ((void(*)(GLenum,GLint,GLsizei))resolved("glDrawArrays"))(GL_TRIANGLE_STRIP,0,4);
 glDisableClientState(GL_TEXTURE_COORD_ARRAY);glDisableClientState(GL_VERTEX_ARRAY);glDisable(GL_TEXTURE_2D);
}
static int point_selftest(void){
 typedef void (*ptrfn)(GLenum,GLsizei,const void*);
 typedef void (*statefn)(GLenum);
 typedef void (*drawfn)(GLenum,GLint,GLsizei);
 ptrfn ptr=(ptrfn)resolved("glPointSizePointerOES");
 statefn enable=(statefn)resolved("glEnableClientState"),disable=(statefn)resolved("glDisableClientState");
 drawfn draw=(drawfn)resolved("glDrawArrays");
 static const GLfloat xy[]={-0.5f,0,0.5f,0};
 static const GLfloat sizes[]={8,0,24,0};
 static const int32_t fixed[]={8*65536,24*65536};
 GLfloat a=0,b=0;
 ptr(GL_FLOAT,8,sizes);int ok=ss_size_at(0,&a)&&ss_size_at(1,&b)&&a==8&&b==24;
 ptr(GL_FIXED,0,fixed);ok=ok&&ss_size_at(0,&a)&&ss_size_at(1,&b)&&a==8&&b==24;
 ptr(GL_FLOAT,-1,sizes);ok=ok&&ss_glGetError()==GL_INVALID_VALUE;
 ptr(GL_FLOAT,8,sizes);
 glClearColor(0,0,0,1);glClear(GL_COLOR_BUFFER_BIT);glMatrixMode(GL_PROJECTION);glLoadIdentity();glMatrixMode(GL_MODELVIEW);glLoadIdentity();glDisable(GL_TEXTURE_2D);glColor4f(1,1,1,1);
 glEnableClientState(GL_VERTEX_ARRAY);glVertexPointer(2,GL_FLOAT,0,xy);enable(SS_POINT_SIZE_ARRAY);
 unsigned before=ss_point_draws;draw(GL_POINTS,0,2);disable(SS_POINT_SIZE_ARRAY);glDisableClientState(GL_VERTEX_ARRAY);glFinish();
 unsigned char small[4]={0},large[4]={0},center[4]={0};
 glReadPixels(248,272,1,1,GL_RGBA,GL_UNSIGNED_BYTE,small);
 glReadPixels(728,272,1,1,GL_RGBA,GL_UNSIGNED_BYTE,large);
 glReadPixels(240,272,1,1,GL_RGBA,GL_UNSIGNED_BYTE,center);
 GLenum err=ss_glGetError();ok=ok&&ss_point_draws-before==2&&!err&&small[0]<32&&large[0]>200&&center[0]>200;
 report("SELFTEST OES point sizes draws=%u pixels=%u/%u/%u error=0x%x %s",ss_point_draws-before,small[0],large[0],center[0],err,ok?"PASS":"FAIL");
 ss_sizes=NULL;return ok;
}

static int graphics_test(void){
 report("BEGIN vitaGL init"); int fallback=vglInitExtended(4*1024*1024,960,544,32*1024*1024,SCE_GXM_MULTISAMPLE_NONE);
 graphics_ready=1;report("vitaGL init returned fallback=%d",fallback);
 const GLubyte *version=glGetString(GL_VERSION);if(!version){report("GL_VERSION missing");return 0;}report("GL_VERSION=%s",version);
 if(!aj_diagnostic){glViewport(0,0,960,544);glClearColor(0,0,0,1);glClear(GL_COLOR_BUFFER_BIT);vglSwapBuffers(GL_FALSE);return 1;}
 static const unsigned char pixels[]={255,32,32,255,32,255,32,255,32,32,255,255,255,220,32,255};
 glViewport(0,0,960,544);glGenTextures(1,&texture);glBindTexture(GL_TEXTURE_2D,texture);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
 glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,2,2,0,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
 GLenum err=glGetError();report("SELFTEST texture error=0x%x",err);if(!texture||err)return 0;
 if(!point_selftest())return 0;
 scene();glFinish();err=glGetError();report("SELFTEST draw error=0x%x",err);vglSwapBuffers(GL_FALSE);
 report("SELFTEST graphics=%s",err?"FAIL":"PASS");return !err;
}


/* Diagnostic call-site veneers, enabled only for constructor 123. */
static __attribute__((noinline,pcs("aapcs"))) uintptr_t trace_main_object(void) {
 report("TRACE BEGIN main_object site=00226fe8");
 uintptr_t r=((uintptr_t (__attribute__((pcs("aapcs"))) *)(void))(mod.load_addr+0x226f08))();
 report("TRACE END main_object result=%08x",(unsigned)r); return r;
}
static __attribute__((noinline,pcs("aapcs"))) void trace_array_add(uintptr_t a, uintptr_t b) {
 report("TRACE BEGIN array_add site=00226ffc");
 ((void (__attribute__((pcs("aapcs"))) *)(uintptr_t, uintptr_t))(mod.load_addr+0x22450c))(a, b);
 report("TRACE END array_add");
}
static __attribute__((noinline,pcs("aapcs"))) uintptr_t trace_selector(uintptr_t a) {
 report("TRACE BEGIN selector site=00227020");
 uintptr_t r=((uintptr_t (__attribute__((pcs("aapcs"))) *)(uintptr_t))(mod.load_addr+0x227e64))(a);
 report("TRACE END selector result=%08x",(unsigned)r); return r;
}
static __attribute__((noinline,pcs("aapcs"))) void trace_register_class(uintptr_t a) {
 report("TRACE BEGIN register_class site=00227080");
 ((void (__attribute__((pcs("aapcs"))) *)(uintptr_t))(mod.load_addr+0x224dbc))(a);
 report("TRACE END register_class");
}
static __attribute__((noinline,pcs("aapcs"))) uintptr_t trace_lookup_pending(uintptr_t a) {
 report("TRACE BEGIN lookup_pending site=002270f0");
 uintptr_t r=((uintptr_t (__attribute__((pcs("aapcs"))) *)(uintptr_t))(mod.load_addr+0x224694))(a);
 report("TRACE END lookup_pending result=%08x",(unsigned)r); return r;
}
static __attribute__((noinline,pcs("aapcs"))) void trace_register_pending_category(uintptr_t a, uintptr_t b) {
 report("TRACE BEGIN register_pending_category site=00227104");
 ((void (__attribute__((pcs("aapcs"))) *)(uintptr_t, uintptr_t))(mod.load_addr+0x225f58))(a, b);
 report("TRACE END register_pending_category");
}
static __attribute__((noinline,pcs("aapcs"))) uintptr_t trace_lookup_category(uintptr_t a) {
 report("TRACE BEGIN lookup_category site=00227148");
 uintptr_t r=((uintptr_t (__attribute__((pcs("aapcs"))) *)(uintptr_t))(mod.load_addr+0x224694))(a);
 report("TRACE END lookup_category result=%08x",(unsigned)r); return r;
}
static __attribute__((noinline,pcs("aapcs"))) void trace_register_category(uintptr_t a, uintptr_t b) {
 report("TRACE BEGIN register_category site=0022715c");
 ((void (__attribute__((pcs("aapcs"))) *)(uintptr_t, uintptr_t))(mod.load_addr+0x225f58))(a, b);
 report("TRACE END register_category");
}
static __attribute__((noinline,pcs("aapcs"))) uintptr_t trace_lookup_deferred(uintptr_t a) {
 report("TRACE BEGIN lookup_deferred site=00227200");
 uintptr_t r=((uintptr_t (__attribute__((pcs("aapcs"))) *)(uintptr_t))(mod.load_addr+0x224694))(a);
 report("TRACE END lookup_deferred result=%08x",(unsigned)r); return r;
}
static __attribute__((noinline,pcs("aapcs"))) uintptr_t trace_lookup_late(uintptr_t a) {
 report("TRACE BEGIN lookup_late site=00227264");
 uintptr_t r=((uintptr_t (__attribute__((pcs("aapcs"))) *)(uintptr_t))(mod.load_addr+0x224694))(a);
 report("TRACE END lookup_late result=%08x",(unsigned)r); return r;
}
static __attribute__((noinline,pcs("aapcs"))) void trace_register_protocol(uintptr_t a) {
 report("TRACE BEGIN register_protocol site=002272f0");
 ((void (__attribute__((pcs("aapcs"))) *)(uintptr_t))(mod.load_addr+0x2282bc))(a);
 report("TRACE END register_protocol");
}
static __attribute__((noinline,pcs("aapcs"))) void trace_link_class_table(void) {
 report("TRACE BEGIN link_class_table site=002272fc");
 ((void (__attribute__((pcs("aapcs"))) *)(void))(mod.load_addr+0x226150))();
 report("TRACE END link_class_table");
}
static const struct {uint32_t off, original; uintptr_t handler;} trace_sites[]={
 {0x226fe8,0xebffffc6,(uintptr_t)&trace_main_object},
 {0x226ffc,0xebfff542,(uintptr_t)&trace_array_add},
 {0x227020,0xeb00038f,(uintptr_t)&trace_selector},
 {0x227080,0xebfff74d,(uintptr_t)&trace_register_class},
 {0x2270f0,0xebfff567,(uintptr_t)&trace_lookup_pending},
 {0x227104,0xebfffb93,(uintptr_t)&trace_register_pending_category},
 {0x227148,0xebfff551,(uintptr_t)&trace_lookup_category},
 {0x22715c,0xebfffb7d,(uintptr_t)&trace_register_category},
 {0x227200,0xebfff523,(uintptr_t)&trace_lookup_deferred},
 {0x227264,0xebfff50a,(uintptr_t)&trace_lookup_late},
 {0x2272f0,0xeb0003f1,(uintptr_t)&trace_register_protocol},
 {0x2272fc,0xebfffb93,(uintptr_t)&trace_link_class_table}
};
static uintptr_t trace_base;
static int trace_install(void){
 unsigned n=sizeof(trace_sites)/sizeof(trace_sites[0]);
 trace_base=mod.patch_head;
 if(trace_base<mod.patch_base || trace_base-mod.patch_base>mod.patch_size || mod.patch_size-(trace_base-mod.patch_base)<8*n || (trace_base&3))return 0;
 for(unsigned i=0;i<n;i++){
  uintptr_t pc=mod.load_addr+trace_sites[i].off;
  int64_t delta=(int64_t)(trace_base+8*i)-(int64_t)(pc+8);
  if(*(uint32_t*)pc!=trace_sites[i].original || delta< -33554432 || delta>33554428 || (delta&3))return 0;
 }
 for(unsigned i=0;i<n;i++){
  uintptr_t pc=mod.load_addr+trace_sites[i].off, v=trace_base+8*i;
  uint32_t veneer[2]={0xe51ff004,(uint32_t)trace_sites[i].handler};
  int64_t delta=(int64_t)v-(int64_t)(pc+8);
  uint32_t branch=0xeb000000|((uint32_t)(delta/4)&0xffffff);
  memcpy((void*)v,veneer,8); memcpy((void*)pc,&branch,4);
 }
 mod.patch_head+=8*n;
 kuKernelFlushCaches((void*)trace_base,8*n); so_flush_caches(&mod);
 report("TRACE installed %u call sites",n); return 1;
}
static void trace_remove(void){
 for(unsigned i=0;i<sizeof(trace_sites)/sizeof(trace_sites[0]);i++) memcpy((void*)(mod.load_addr+trace_sites[i].off),&trace_sites[i].original,4);
 so_flush_caches(&mod); report("TRACE removed");
}


extern void category_probe_entry(void);
uintptr_t category_probe_resume;
static unsigned category_count;
static const char *elf_name(uintptr_t a){
 for(unsigned i=0;i<128;i++){if(a>UINTPTR_MAX-i || !mapped(a+i))return "<outside ELF>";if(!*(const char*)(a+i))return (const char*)a;}
 return "<long name>";
}
void category_probe_log(uintptr_t cat,uintptr_t cls){
 unsigned n=++category_count;
 if((cat&3)||!mapped(cat)||!mapped(cat+12)||(cls&3)||!mapped(cls)||!mapped(cls+8)){report("CATEGORY n=%u cat=%08x cls=%08x outside ELF",n,(unsigned)cat,(unsigned)cls);return;}
 const uint32_t *c=(const uint32_t*)cat;
 report("CATEGORY n=%u name=%s target=%s class=%s",n,elf_name(c[0]),elf_name(c[1]),elf_name(((uint32_t*)cls)[2]));
 for(unsigned k=2;k<=3;k++){
  uintptr_t m=c[k];if(!m)continue;
  if((m&3)||!mapped(m)||!mapped(m+4)){report("CATEGORY list outside ELF");continue;}
  unsigned count=((uint32_t*)m)[1];if(count>1024){report("CATEGORY invalid count=%u",count);continue;}
  for(unsigned i=0;i<count;i++){
   uintptr_t a=m+8+12*i;if(!mapped(a)||!mapped(a+8))break;
   const uint32_t *v=(const uint32_t*)a;
   report("CATEGORY method kind=%u name=%s imp=%08x",k,elf_name(v[0]),v[2]);
  }
 }
}
static int category_probe_install(void){
 uintptr_t pc=mod.load_addr+0x225f58,v=mod.patch_head;
 if(v<mod.patch_base||v-mod.patch_base>mod.patch_size||mod.patch_size-(v-mod.patch_base)<8||(v&3))return 0;
 int64_t d=(int64_t)v-(int64_t)(pc+8);
 if(*(uint32_t*)pc!=0xe92d49f0||d< -33554432||d>33554428||(d&3))return 0;
 category_probe_resume=pc+4;
 uint32_t veneer[2]={0xe51ff004,(uint32_t)(uintptr_t)&category_probe_entry};
 uint32_t branch=0xea000000|((uint32_t)(d/4)&0xffffff);
 memcpy((void*)v,veneer,8);memcpy((void*)pc,&branch,4);mod.patch_head+=8;
 kuKernelFlushCaches((void*)v,8);so_flush_caches(&mod);report("CATEGORY probe installed");return 1;
}

/* Run once, in ELF array order, after the validated loader and graphics tests. */
static int original_init(void){
 if(!audit_runtime())return 0;
 game_unwind_enabled=1;
 if(!category_probe_install()){report("CATEGORY install FAIL");return 0;}
 unsigned completed=0;
 for(unsigned i=1;i<506;i++){
  uintptr_t addr=(uintptr_t)mod.init_array[i];
  report("CTOR BEGIN index=%u offset=%08x",i,(unsigned)(addr-mod.load_addr));
  if(logfile && ck_logs && aj_diagnostic) fflush(logfile);
  if(!logfile)return 0;
  if(i==123 && !trace_install()){report("TRACE install FAIL");return 0;}
  ((void (__attribute__((pcs("aapcs"))) *)(void))addr)();
  if(i==123)trace_remove();
  completed++;
  report("CTOR END index=%u completed=%u",i,completed);
  if(logfile && ck_logs && aj_diagnostic) fflush(logfile);
  if(!logfile)return 0;
 }
 report("CATEGORY total after constructors=%u",category_count);
 report("ORIGINAL constructors=%u/505 %s; JNI_OnLoad NOT called",completed,completed==505?"PASS":"FAIL");
 return completed==505;
}

/* Minimal JNI string bridge for the verified native setters only. */
static const char apk_path[]=ROOT "game.apk", files_path[]=ROOT "files", external_path[]=ROOT "external";
static uintptr_t env_table[233];
static uintptr_t *env_handle=env_table;
static unsigned string_calls;
static const char app_version[]="1.0.5", country[]="BR";
static unsigned activity_token;
static void jni_unsupported(void){report("JNI unsupported operation; stopping");sceKernelExitProcess(1);}
static const char *jni_utf(void *env, const void *str, unsigned char *copy){
 if(env!=&env_handle || (str!=apk_path && str!=files_path && str!=external_path && str!=app_version && str!=country)){report("JNI unexpected string token");sceKernelExitProcess(1);return NULL;}
 if(copy)*copy=0; string_calls++; report("JNI GetStringUTFChars %s",(const char*)str);return str;
}
static unsigned music_volume_method;
static float music_volume=1.0f;
static unsigned fps_class, fps_method, fps_calls, pref_int_method, pref_set_int_method, flurry_start_method, nf_badge_method, reset_ad_method, chartboost_method, ads_disabled_method;
/* Stable string tokens for the diagnostic run; never dereference arbitrary JNI tokens. */
static char pref_keys[128][256];
static unsigned pref_key_count;
static int32_t pref_values[128];
static void *jni_new_utf(void *env,const char *str){
 if(env!=&env_handle || !str){jni_unsupported();return NULL;}
 size_t n=strnlen(str,256);
 if(n==256){report("JNI NewStringUTF too long");jni_unsupported();return NULL;}
 for(unsigned i=0;i<pref_key_count;i++)if(!strcmp(pref_keys[i],str))return pref_keys[i];
 if(pref_key_count==128){report("JNI string pool exhausted");jni_unsupported();return NULL;}
 char *out=pref_keys[pref_key_count++];memcpy(out,str,n+1);
 report("JNI NewStringUTF %s",out);return out;
}
/* CI: bounded JNI object-array bridge for Android message boxes. */
static unsigned ci_method,ci_string_class;
static struct {int count; void *items[32];} ci_array;
static int ci_active,ci_id,ci_cancel=-1;
static const char *ci_string(void *v){
 for(unsigned i=0;i<pref_key_count;i++)if(v==pref_keys[i])return pref_keys[i];
 return "";
}
static void *ci_new_array(void *env,int n,void *cls,void *initial){
 if(env!=&env_handle||cls!=&ci_string_class||n<0||n>32){jni_unsupported();return NULL;}
 ci_array.count=n;for(int i=0;i<n;i++)ci_array.items[i]=initial;return &ci_array;
}
static void ci_set_array(void *env,void *a,int i,void *v){
 if(env!=&env_handle||a!=&ci_array||i<0||i>=ci_array.count){jni_unsupported();return;}
 ci_array.items[i]=v;
}
static void ci_message(const void *args){
 struct {int id;void *title,*body,*buttons;} a;memcpy(&a,args,sizeof a);
 ci_id=a.id;ci_cancel=-1;
 report("CI MESSAGE id=%d title=%s body=%s",a.id,ci_string(a.title),ci_string(a.body));
 if(a.buttons==&ci_array)for(int i=0;i<ci_array.count;i++){
  const char *b=ci_string(ci_array.items[i]);report("CI BUTTON index=%d label=%s",i,b);
  if(!strcasecmp(b,"cancel")||!strcasecmp(b,"no")||!strcasecmp(b,"close")||!strcasecmp(b,"ok")||!strcasecmp(b,"back")||!strcasecmp(b,"not now"))ci_cancel=i;
 }
 ci_active=1;report("CI MESSAGE OPEN cancel=%d",ci_cancel);
}
static const struct {const char *name,*sig;} audio_methods[]={
 {"getBackgroundMusicVolume","()F"},
 {"getDurationForSound","(Ljava/lang/String;)I"},
 {"getEffectsVolume","()F"},
 {"isBackgroundMusicPlaying","()Z"},
 {"pauseAllSounds","()V"},
 {"pauseBackgroundMusic","()V"},
 {"pauseEffect","(I)V"},
 {"playBackgroundMusic","(Ljava/lang/String;Z)V"},
 {"playEffect","(I)V"},
 {"playEffect","(IFFIF)V"},
 {"playEffect","(IFFIIF)V"},
 {"playEffect","(IIF)V"},
 {"playEffect","(IIIF)V"},
 {"preloadEffect","(Ljava/lang/String;)I"},
 {"resumeAllSounds","()V"},
 {"resumeBackgroundMusic","()V"},
 {"rewindBackgroundMusic","()V"},
 {"setBackgroundMusicVolume","(F)V"},
 {"setEffectGain","(IF)V"},
 {"setEffectLooping","(IZ)V"},
 {"setEffectPitch","(IF)V"},
 {"setEffectsVolume","(F)V"},
 {"stopBackgroundMusic","()V"},
 {"stopEffect","(I)V"},
 {"unloadEffect","(Ljava/lang/String;)V"},
 };
static float effects_volume=1.0f;
static int music_playing,music_loaded;
static int audio_id(void *method){for(unsigned i=0;i<sizeof audio_methods/sizeof audio_methods[0];i++)if(method==(void*)&audio_methods[i])return (int)i;return -1;}
static const char *audio_string(const void *args){void *key=NULL; if(!args){jni_unsupported();return NULL;} memcpy(&key,args,sizeof key);for(unsigned i=0;i<pref_key_count;i++)if(key==pref_keys[i])return pref_keys[i];jni_unsupported();return NULL;}
static float audio_float(const void *args){double v;memcpy(&v,(const void*)(((uintptr_t)args+7u)&~(uintptr_t)7u),8);return (float)v;}
#include "music.h"
static int audio_valid(void *env,void *cls,int id,char ret){return env==&env_handle && cls==&fps_class && id>=0 && strchr(audio_methods[id].sig,')')[1]==ret;}
static unsigned char jni_static_bool_v(void *env,void *cls,void *method,const void *args){(void)args;int id=audio_id(method);if(!audio_valid(env,cls,id,'Z')){jni_unsupported();return 0;}pthread_mutex_lock(&music_lock);int playing=music_active;pthread_mutex_unlock(&music_lock);return playing!=0;}
static float __attribute__((pcs("aapcs"))) jni_static_float_v(void *env,void *cls,void *method,const void *args){(void)args;int id=audio_id(method);if(!audio_valid(env,cls,id,'F')){jni_unsupported();return 0;}pthread_mutex_lock(&music_lock);float value=id==0?music_volume:effects_volume;pthread_mutex_unlock(&music_lock);return value;}
static unsigned effect_key(const char *key){const char *base=strrchr(key,'/');base=base?base+1:key;char *end;unsigned long n=strtoul(base,&end,10);return n>=1&&n<=21&&n!=15&&(!strcmp(end,".mp3")||!strcmp(end,".wav"))?(unsigned)n:0;}
static int audio_int(int id,const void *args){const char *key=audio_string(args);if(!key)return 0;unsigned n=effect_key(key);int result=0;pthread_mutex_lock(&music_lock);if(n&&effect_load(n))result=id==13?n:(int)(effects[n].frames/48);pthread_mutex_unlock(&music_lock);if(aj_diagnostic || !result)report("AUDIO %s %s -> %d",audio_methods[id].name,key,result);return result;}
static void audio_void(int id,const void *args){
 if(id==7){const char *key=audio_string(args);if(!key)return;int loop;memcpy(&loop,(const char*)args+4,4);music_start(key,loop!=0);return;}
 if(id==4||id==5||id==14||id==15||id==16||id==17||id==22){music_command(id,args);if(id==4||id==14){pthread_mutex_lock(&music_lock);for(unsigned j=0;j<8;j++)if(voices[j].id)voices[j].paused=id==4;pthread_mutex_unlock(&music_lock);}return;}
 uint64_t ak2_audio_start=(ck_logs && id>=8 && id<=12)?sceKernelGetProcessTimeWide():0;
 unsigned n=0;int ok=0;if(id==24)n=effect_key(audio_string(args));else if(id!=21)memcpy(&n,args,4);
 pthread_mutex_lock(&music_lock);
 if(id==21){effects_volume=audio_float(args);ok=1;}
 else if(id>=8&&id<=12){ok=effect_play(n);}
 else if(id==24&&n&&effects[n].pcm){for(unsigned j=0;j<8;j++)if(voices[j].id==n)voices[j].id=0;if(aj_diagnostic){effect_bytes-=effects[n].frames*4;free(effects[n].pcm);effects[n].pcm=NULL;effects[n].frames=0;}ok=1;}
 else if(n>=1&&n<=21&&n!=15){for(unsigned j=0;j<8;j++)if(voices[j].id==n){switch(id){case 6:voices[j].paused=1;break;case 18:{float v=audio_float((const char*)args+4);voices[j].gain=v>=0&&v<=1?v:1;break;}case 19:{int v;memcpy(&v,(const char*)args+4,4);voices[j].loop=v!=0;break;}case 20:{float v=audio_float((const char*)args+4);voices[j].pitch=v>=0.5f&&v<=2?v:1;break;}case 23:voices[j].id=0;break;}ok=1;}}
 pthread_mutex_unlock(&music_lock);if(id>=8&&id<=12&&ok)music_ensure_worker();if(ak2_audio_start){ak2_audio++;ak2_audio_us+=sceKernelGetProcessTimeWide()-ak2_audio_start;}if(aj_diagnostic || !(id>=8 && id<=12))report("AUDIO %s id=%u result=%d",audio_methods[id].name,n,ok);
}
/* Exercise the same JNI audio handlers using ARM-aligned synthetic arguments. */
static void audio_command_test(void){
 static unsigned step=0; static unsigned baseline=0; static int failed=0;
 unsigned char args[16] __attribute__((aligned(8)))={0};
 unsigned n=13; int flag=1; double value; void *key=jni_new_utf(&env_handle,"13.mp3");
 if(!key){report("AT TEST invalid key");return;}
 memcpy(args,&n,4);
 switch(step){
 case 0:
  pthread_mutex_lock(&music_lock);baseline=effect_bytes-(effects[n].pcm?effects[n].frames*4:0);pthread_mutex_unlock(&music_lock);
  memcpy(args,&key,sizeof key);if(audio_int(13,args)!=13)failed=1;
  report("AT TEST duration_ms=%d",audio_int(1,args));memcpy(args,&n,4);
  audio_void(8,args);memcpy(args+4,&flag,4);audio_void(19,args);
  value=0.5;memcpy(args+8,&value,8);audio_void(18,args);
  value=1.5;memcpy(args+8,&value,8);audio_void(20,args);
  pthread_mutex_lock(&music_lock);int found=0;for(unsigned j=0;j<8;j++)if(voices[j].id==n&&voices[j].loop&&voices[j].gain==0.5f&&voices[j].pitch==1.5f)found=1;pthread_mutex_unlock(&music_lock);if(!found)failed=1;
  report("AT TEST step=0 loop gain pitch state=%d",found);break;
 case 1:
  audio_void(6,args);pthread_mutex_lock(&music_lock);int paused=0;for(unsigned j=0;j<8;j++)if(voices[j].id==n&&voices[j].paused)paused=1;pthread_mutex_unlock(&music_lock);if(!paused)failed=1;report("AT TEST step=1 paused=%d",paused);break;
 case 2:
  audio_void(14,args);pthread_mutex_lock(&music_lock);int resumed=0;for(unsigned j=0;j<8;j++)if(voices[j].id==n&&!voices[j].paused)resumed=1;pthread_mutex_unlock(&music_lock);if(!resumed)failed=1;report("AT TEST step=2 resumed=%d",resumed);break;
 case 3:
  audio_void(23,args);memcpy(args,&key,sizeof key);audio_void(24,args);
  pthread_mutex_lock(&music_lock);int freed=!effects[n].pcm&&effect_bytes==baseline;pthread_mutex_unlock(&music_lock);if(!freed)failed=1;report("AT TEST step=3 freed=%d baseline=%u",freed,baseline);break;
 case 4:
  memcpy(args,&key,sizeof key);if(audio_int(13,args)!=13)failed=1;memcpy(args,&n,4);audio_void(8,args);report("AT TEST step=4 reload; state_result=%s",failed?"FAIL":"PASS");break;
 }
 step=(step+1)%5;if(!step)failed=0;
}
static int jni_static_int_v(void *env,void *cls,void *method,const void *args){
 if(env==&env_handle && cls==&fps_class && method==&ads_disabled_method){report("JNI getAdsDisabled -> 1 (offline policy)");return 1;}
 if(env==&env_handle && cls==&fps_class && method==&chartboost_method && args){int32_t value;memcpy(&value,args,sizeof value);report("JNI showChartboostAd value=%d -> 0 (offline; no ad shown)",(int)value);return 0;}
 int aid=audio_id(method);if(audio_valid(env,cls,aid,'I'))return audio_int(aid,args);
 if(env!=&env_handle || cls!=&fps_class || method!=&pref_int_method || !args){jni_unsupported();return 0;}
 void *key=NULL;memcpy(&key,args,sizeof key);
 for(unsigned i=0;i<pref_key_count;i++)if(key==pref_keys[i]){
 report("JNI SharedPreferences_getInt key=%s value=%d",pref_keys[i],(int)pref_values[i]);return pref_values[i];}
 report("JNI preference invalid key token");jni_unsupported();return 0;
}
static float requested_fps=60.0f;
static int vm_attach(void *vm, void **env, void *args);
static void *jni_find_class(void *env,const char *name){
 if(aj_diagnostic || aj_booting)report("JNI FindClass %s",name?name:"(null)");
 if(env==&env_handle && name && !strcmp(name,"java/lang/String"))return &ci_string_class;
 if(env==&env_handle && name && !strcmp(name,"com/miniclip/nativeJNI/cocojava"))return &fps_class;
 jni_unsupported();return NULL;
}
static void *jni_static_method(void *env,void *cls,const char *name,const char *sig){
 if(aj_diagnostic || aj_booting)report("JNI GetStaticMethodID %s %s",name?name:"(null)",sig?sig:"(null)");
 if(env==&env_handle && cls==&fps_class && name && sig && !strcmp(name,"showMessageBox") && !strcmp(sig,"(ILjava/lang/String;Ljava/lang/String;[Ljava/lang/String;)V"))return &ci_method;
 if(env==&env_handle && cls==&fps_class && name && sig)for(unsigned i=0;i<sizeof audio_methods/sizeof audio_methods[0];i++)if(!strcmp(name,audio_methods[i].name)&&!strcmp(sig,audio_methods[i].sig))return (void*)&audio_methods[i];
 if(env==&env_handle && cls==&fps_class && name && sig && !strcmp(name,"setFPS") && !strcmp(sig,"(F)V"))return &fps_method;
 if(env==&env_handle && cls==&fps_class && name && sig && !strcmp(name,"SharedPreferences_getInt") && !strcmp(sig,"(Ljava/lang/String;)I"))return &pref_int_method;
 if(env==&env_handle && cls==&fps_class && name && sig && !strcmp(name,"SharedPreferences_setInt") && !strcmp(sig,"(Ljava/lang/String;I)V"))return &pref_set_int_method;
 if(env==&env_handle && cls==&fps_class && name && sig && !strcmp(name,"startFlurrySession") && !strcmp(sig,"(Ljava/lang/String;)V"))return &flurry_start_method;
 if(env==&env_handle && cls==&fps_class && name && sig && !strcmp(name,"getAdsDisabled") && !strcmp(sig,"()I"))return &ads_disabled_method;
 if(env==&env_handle && cls==&fps_class && name && sig && !strcmp(name,"showChartboostAd") && !strcmp(sig,"(I)I"))return &chartboost_method;
 if(env==&env_handle && cls==&fps_class && name && sig && !strcmp(name,"resetAdTriggerCount") && !strcmp(sig,"()V"))return &reset_ad_method;
 if(env==&env_handle && cls==&fps_class && name && sig && !strcmp(name,"NF_setShowBadge") && !strcmp(sig,"(I)V"))return &nf_badge_method;
 if(env==&env_handle && cls==&fps_class && name && sig && !strcmp(name,"setBackgroundMusicVolume") && !strcmp(sig,"(F)V"))return &music_volume_method;
 jni_unsupported();return NULL;
}
/* ARM Android va_list points to the argument area; float is promoted to double. */
static void jni_static_void_v(void *env,void *cls,void *method,const void *args){
 if(env==&env_handle && cls==&fps_class && method==&reset_ad_method){report("JNI resetAdTriggerCount ignored (offline ads disabled)");return;}
 if(env!=&env_handle || cls!=&fps_class || !args){jni_unsupported();return;}
 if(method==&ci_method){ci_message(args);return;}
 int aid=audio_id(method);if(audio_valid(env,cls,aid,'V')){audio_void(aid,args);return;}
 if(method==&nf_badge_method){
  int32_t value;memcpy(&value,args,sizeof value);
  report("JNI NF_setShowBadge value=%d (original Java log-only)",(int)value);return;
 }
 if(method==&flurry_start_method){
  void *token=NULL;memcpy(&token,args,sizeof token);
  for(unsigned i=0;i<pref_key_count;i++)if(token==pref_keys[i]){
   report("JNI startFlurrySession ignored (offline; no telemetry)");return;
  }
  report("JNI Flurry invalid string token");jni_unsupported();return;
 }
 if(method==&pref_set_int_method){
  void *key=NULL; int32_t value;
  memcpy(&key,args,sizeof key); memcpy(&value,(const unsigned char*)args+sizeof key,sizeof value);
  for(unsigned i=0;i<pref_key_count;i++)if(key==pref_keys[i]){
   pref_values[i]=value;report("JNI SharedPreferences_setInt key=%s value=%d (session only)",pref_keys[i],(int)value);return;
  }
  report("JNI preference invalid write key");jni_unsupported();return;
 }
 if(method==&music_volume_method){uintptr_t a=((uintptr_t)args+7u)&~(uintptr_t)7u;double v;memcpy(&v,(const void*)a,sizeof v);pthread_mutex_lock(&music_lock);music_volume=(float)v;pthread_mutex_unlock(&music_lock);report("JNI setBackgroundMusicVolume=%f",v);return;}
 if(method!=&fps_method){jni_unsupported();return;}
 uintptr_t aligned=((uintptr_t)args+7u)&~(uintptr_t)7u;
 double fps;memcpy(&fps,(const void*)aligned,sizeof fps);
 if(!(fps>0.0 && fps<=240.0)){report("JNI invalid FPS %f",fps);jni_unsupported();return;}
 requested_fps=(float)fps;fps_calls++;report("JNI setFPS=%f calls=%u",fps,fps_calls);
}
static int vm_getenv(void *vm, void **env, int version);
static uintptr_t vm_table[8]={0,0,0,0,(uintptr_t)&vm_attach,0,(uintptr_t)&vm_getenv,0};
static uintptr_t *vm_handle=vm_table;
static int vm_getenv(void *vm, void **env, int version){
 if(!env || vm!=&vm_handle)return -1; *env=NULL;
 if(version!=0x10002 && version!=0x10004 && version!=0x10006)return -3;
 *env=&env_handle;return 0;
}
static int vm_attach(void *vm,void **env,void *args){
 (void)args;int rc=vm_getenv(vm,env,0x10004);if(aj_diagnostic || aj_booting || rc)report("JNI AttachCurrentThread rc=%d",rc);return rc;
}
static int original_jni(void){
 uintptr_t entry=so_symbol(&mod,"JNI_OnLoad"), global=so_symbol(&mod,"gJavaVM");
 if(entry!=mod.load_addr+0x5228c8 || global!=mod.load_addr+0x727bdc || *(uint32_t*)(mod.load_addr+0x60783c)!=global){report("JNI address audit FAIL");return 0;}
 report("JNI BEGIN OnLoad entry=%08x global=%08x VM=%08x",(unsigned)entry,(unsigned)global,(unsigned)(uintptr_t)&vm_handle);
 int result=((int (__attribute__((pcs("aapcs"))) *)(void*,void*))entry)(&vm_handle,NULL);
 uintptr_t stored=*(volatile uint32_t*)global;
 report("JNI END version=%08x stored=%08x",(unsigned)result,(unsigned)stored);
 int ok=result==0x00010004 && stored==(uintptr_t)&vm_handle;
 report("ORIGINAL JNI_OnLoad=%s; Mrun NOT called",ok?"PASS":"FAIL");return ok;
}

static int original_config(void){
 const char *prefix="Java_com_miniclip_nativeJNI_CocoJNI_";
 const char *names[]={"MsetFilesPath","MsetAPKPath","MrealDisplayInfo","MdisplayInfo","MsetDensity"};
 const uint32_t offsets[]={0x5320b0,0x532048,0x531a30,0x531a60,0x533c64};
 uintptr_t fn[5]; char name[128];
 for(unsigned i=0;i<5;i++){snprintf(name,sizeof name,"%s%s",prefix,names[i]);fn[i]=so_symbol(&mod,name);if(fn[i]!=mod.load_addr+offsets[i])return 0;}
 for(unsigned i=4;i<233;i++)env_table[i]=(uintptr_t)&jni_unsupported;
 env_table[169]=(uintptr_t)&jni_utf;
 env_table[6]=(uintptr_t)&jni_find_class;
 env_table[113]=(uintptr_t)&jni_static_method;
 env_table[142]=(uintptr_t)&jni_static_void_v;
 env_table[167]=(uintptr_t)&jni_new_utf;
 env_table[172]=(uintptr_t)&ci_new_array;
 env_table[174]=(uintptr_t)&ci_set_array;
 env_table[130]=(uintptr_t)&jni_static_int_v;
 env_table[118]=(uintptr_t)&jni_static_bool_v;
 env_table[136]=(uintptr_t)&jni_static_float_v;
 void *env=NULL;if(vm_getenv(&vm_handle,&env,0x10004)||env!=&env_handle)return 0;
 if(mkdir(files_path,0777)<0 && errno!=EEXIST)return 0;
 if(mkdir(external_path,0777)<0 && errno!=EEXIST)return 0;
 report("CONFIG BEGIN MsetFilesPath");
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*,const void*,const void*))fn[0])(env,NULL,files_path,external_path);
 if(strcmp((char*)(mod.load_addr+0x6e6b90),files_path)||strcmp((char*)(mod.load_addr+0x6e6fb0),external_path))return 0;
 report("CONFIG END MsetFilesPath PASS");
 report("CONFIG BEGIN MsetAPKPath");
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*,const void*))fn[1])(env,NULL,apk_path);
 if(strcmp((char*)(mod.load_addr+0x6e6790),apk_path))return 0;
 char **assets=*(char***)(mod.load_addr+0x7298c8);unsigned count=0;
 if(assets)while(count<4096 && assets[count])count++;
 report("CONFIG END MsetAPKPath assets=%u strings=%u",count,string_calls);
 if(count!=281 || string_calls!=3)return 0;
 for(unsigned i=2;i<4;i++){
 report("CONFIG BEGIN %s",names[i]);
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*,int,int))fn[i])(env,NULL,960,544);
 report("CONFIG END %s",names[i]);
 }
 report("CONFIG BEGIN MsetDensity");
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*,float))fn[4])(env,NULL,1.0f);
 int dw=*(int*)(mod.load_addr+0x6e60b8), dh=*(int*)(mod.load_addr+0x6e60bc);
 int rw=*(int*)(mod.load_addr+0x6e60c0), rh=*(int*)(mod.load_addr+0x6e60c4);
 float density=*(float*)(mod.load_addr+0x727ff0);
 report("CONFIG observed device=%dx%d real=%dx%d screen=%dx%d density=%f",dw,dh,rw,rh,*(int*)(mod.load_addr+0x6e60b0),*(int*)(mod.load_addr+0x6e60b4),(double)density);
 if(dw!=960 || dh!=544 || rw!=960 || rh!=544 || density!=1.0f){report("CONFIG display validation FAIL");return 0;}
 report("CONFIG real=960x544 device=960x544 density=1.0 PASS");
 report("ORIGINAL configuration=PASS; Mrun NOT called");return 1;
}

static const char *run_trace_names[]={"checkFPS","class_lookup","method_lookup_1","method_call_1","method_lookup_2","method_call_2","init_gl_surface","setFPS","UIApplicationMain"};
void run_trace_log(unsigned id,unsigned end,unsigned a,unsigned b){report("MRUN %s %s r0=%08x r1=%08x",end?"END":"BEGIN",run_trace_names[id],a,b);}
uintptr_t run_trace_targets[9];
extern void run_trace_0(void);
extern void run_trace_1(void);
extern void run_trace_2(void);
extern void run_trace_3(void);
extern void run_trace_4(void);
extern void run_trace_5(void);
extern void run_trace_6(void);
extern void run_trace_7(void);
extern void run_trace_8(void);
static const struct {uint32_t off,original,target; uintptr_t handler;} run_sites[]={
{0x499e34,0xebffff83,0x499c48,(uintptr_t)&run_trace_0},
{0x499e48,0xebf62a5f,0x2247cc,(uintptr_t)&run_trace_1},
{0x499e60,0xebf6364f,0x2277a4,(uintptr_t)&run_trace_2},
{0x499e70,0xe12fff32,0x0,(uintptr_t)&run_trace_3},
{0x499e80,0xebf63647,0x2277a4,(uintptr_t)&run_trace_4},
{0x499e90,0xe12fff32,0x0,(uintptr_t)&run_trace_5},
{0x499eac,0xeb020bff,0x51ceb0,(uintptr_t)&run_trace_6},
{0x499eb8,0xeb02349b,0x52712c,(uintptr_t)&run_trace_7},
{0x499ed8,0xeb000f39,0x49dbc4,(uintptr_t)&run_trace_8},
};
static uintptr_t run_trace_base;
static int run_trace_install(void){
 unsigned n=sizeof(run_sites)/sizeof(run_sites[0]);
 run_trace_base=mod.patch_head;
 if(run_trace_base<mod.patch_base || run_trace_base-mod.patch_base>mod.patch_size || mod.patch_size-(run_trace_base-mod.patch_base)<8*n || (run_trace_base&3))return 0;
 for(unsigned i=0;i<n;i++){
  uintptr_t pc=mod.load_addr+run_sites[i].off;
  int64_t delta=(int64_t)(run_trace_base+8*i)-(int64_t)(pc+8);
  if(*(uint32_t*)pc!=run_sites[i].original || delta< -33554432 || delta>33554428 || (delta&3))return 0;
 }
 for(unsigned i=0;i<n;i++){
  run_trace_targets[i]=mod.load_addr+run_sites[i].target;
  uintptr_t pc=mod.load_addr+run_sites[i].off, v=run_trace_base+8*i;
  uint32_t veneer[2]={0xe51ff004,(uint32_t)run_sites[i].handler};
  int64_t delta=(int64_t)v-(int64_t)(pc+8);
  uint32_t branch=0xeb000000|((uint32_t)(delta/4)&0xffffff);
  memcpy((void*)v,veneer,8); memcpy((void*)pc,&branch,4);
 }
 mod.patch_head+=8*n;
 kuKernelFlushCaches((void*)run_trace_base,8*n); so_flush_caches(&mod);
 report("MRUN TRACE installed %u call sites",n); return 1;
}
static void run_trace_remove(void){
 for(unsigned i=0;i<sizeof(run_sites)/sizeof(run_sites[0]);i++) memcpy((void*)(mod.load_addr+run_sites[i].off),&run_sites[i].original,4);
 so_flush_caches(&mod); report("MRUN TRACE removed");
}



/* Entry probe: execute the displaced original instruction, then resume. */
extern void objc_probe_entry(void);
uintptr_t objc_probe_resume;
static unsigned objc_probe_count;

void objc_probe_log(uintptr_t cls, uintptr_t caller){
 unsigned n=++objc_probe_count;
 if(ak151_active && sceKernelGetThreadId()==ak151_thread)ak151_classes++;
 if(!(cls&3) && mapped(cls) && cls<=UINTPTR_MAX-28 && mapped(cls+28)){
  const uint32_t *c=(const uint32_t*)cls;
  report("OBKC INIT n=%u frame=%d cls=%08x caller=%08x isa=%08x super=%08x nameptr=%08x flags=%08x methods=%08x",n,objc_probe_frame,(unsigned)cls,(unsigned)caller,c[0],c[1],c[2],c[4],c[7]);
 }else report("OBKC INIT n=%u frame=%d cls=%08x caller=%08x outside ELF class range",n,objc_probe_frame,(unsigned)cls,(unsigned)caller);
}
static int objc_probe_install(void){
 uintptr_t pc=mod.load_addr+0x226224, v=mod.patch_head;
 if(v<mod.patch_base || v-mod.patch_base>mod.patch_size || mod.patch_size-(v-mod.patch_base)<8 || (v&3))return 0;
 int64_t delta=(int64_t)v-(int64_t)(pc+8);
 if(*(uint32_t*)pc!=0xe92d48f0 || delta< -33554432 || delta>33554428 || (delta&3))return 0;
 objc_probe_resume=pc+4;
 uint32_t veneer[2]={0xe51ff004,(uint32_t)(uintptr_t)&objc_probe_entry};
 uint32_t branch=0xea000000|((uint32_t)(delta/4)&0xffffff);
 memcpy((void*)v,veneer,8); memcpy((void*)pc,&branch,4); mod.patch_head+=8;
 kuKernelFlushCaches((void*)v,8);so_flush_caches(&mod);
 report("OBKC entry probe installed");return 1;
}


extern void image_probe_data(void),image_probe_file(void),image_probe_decode(void);
uintptr_t image_resume_data,image_resume_file,image_resume_decode;
void image_probe_log(unsigned kind,uintptr_t a,uintptr_t b,uintptr_t c,uintptr_t caller){
 if(kind<3 && ak151_active)ak151_image_start[kind]=ak151_begin();
 report("IMAGE BEGIN kind=%u frame=%d r0=%08x r1=%08x r2=%08x caller=%08x",kind,objc_probe_frame,(unsigned)a,(unsigned)b,(unsigned)c,(unsigned)caller);
}
extern void image_end_data(void),image_end_file(void),image_end_decode(void);
void image_end_log(unsigned kind,uintptr_t result){
 if(kind<3 && ak151_active && sceKernelGetThreadId()==ak151_thread){ak151_end(6+kind,ak151_image_start[kind],0);ak151_image_start[kind]=0;}
 report("IMAGE END kind=%u frame=%d result=%08x",kind,objc_probe_frame,(unsigned)result);
}
static int image_end_install(void){
 const uint32_t offsets[]={0x49d16c,0x49d778,0x49d57c};
 const uint32_t expected[]={0xe8bd89f0,0xe8bd89f0,0xe8bd8ff0};
 const uintptr_t handlers[]={(uintptr_t)image_end_data,(uintptr_t)image_end_file,(uintptr_t)image_end_decode};
 uintptr_t v=mod.patch_head;
 if(v<mod.patch_base || v-mod.patch_base>mod.patch_size || mod.patch_size-(v-mod.patch_base)<24 || (v&3))return 0;
 for(unsigned i=0;i<3;i++){
  uintptr_t pc=mod.load_addr+offsets[i];int64_t d=(int64_t)(v+8*i)-(int64_t)(pc+8);
  if(*(uint32_t*)pc!=expected[i] || d< -33554432 || d>33554428 || (d&3))return 0;
 }
 for(unsigned i=0;i<3;i++){
  uintptr_t pc=mod.load_addr+offsets[i],at=v+8*i;int64_t d=(int64_t)at-(int64_t)(pc+8);
  uint32_t veneer[]={0xe51ff004,(uint32_t)handlers[i]},branch=0xea000000|((uint32_t)(d/4)&0xffffff);
  memcpy((void*)at,veneer,8);memcpy((void*)pc,&branch,4);
 }
 mod.patch_head+=24;kuKernelFlushCaches((void*)v,24);so_flush_caches(&mod);report("IMAGE return probes installed");return 1;
}
static int image_probe_install(void){
 const uint32_t offsets[]={0x49d004,0x49d5e0,0x49d180};
 const uint32_t expected[]={0xe92d49f0,0xe92d49f0,0xe92d4ff0};
 const uintptr_t handlers[]={(uintptr_t)image_probe_data,(uintptr_t)image_probe_file,(uintptr_t)image_probe_decode};
 uintptr_t *resumes[]={&image_resume_data,&image_resume_file,&image_resume_decode};
 uintptr_t v=mod.patch_head;
 if(v<mod.patch_base || v-mod.patch_base>mod.patch_size || mod.patch_size-(v-mod.patch_base)<24 || (v&3))return 0;
 for(unsigned i=0;i<3;i++){
  uintptr_t pc=mod.load_addr+offsets[i];int64_t d=(int64_t)(v+8*i)-(int64_t)(pc+8);
  if(*(uint32_t*)pc!=expected[i] || d< -33554432 || d>33554428 || (d&3))return 0;
 }
 for(unsigned i=0;i<3;i++){
  uintptr_t pc=mod.load_addr+offsets[i],at=v+8*i;int64_t d=(int64_t)at-(int64_t)(pc+8);
  uint32_t veneer[]={0xe51ff004,(uint32_t)handlers[i]},branch=0xea000000|((uint32_t)(d/4)&0xffffff);
  *resumes[i]=pc+4;memcpy((void*)at,veneer,8);memcpy((void*)pc,&branch,4);
 }
 mod.patch_head+=24;kuKernelFlushCaches((void*)v,24);so_flush_caches(&mod);report("IMAGE probes installed: 0=data 1=file 2=decode");return 1;
}

extern void lookup_miss_entry(void);
uintptr_t lookup_miss_resume;
static unsigned lookup_miss_count;
void lookup_miss_log(uintptr_t receiver,uintptr_t selector,uintptr_t cls,uintptr_t caller){
 const char *name=elf_name(selector);
 const char *class_name="<outside ELF>";
 if(!(cls&3)&&mapped(cls)&&mapped(cls+8))class_name=elf_name(((uint32_t*)cls)[2]);
 report("LOOKUP MISS n=%u frame=%d receiver=%08x selector=%08x name=%s class=%08x class_name=%s caller=%08x",++lookup_miss_count,objc_probe_frame,(unsigned)receiver,(unsigned)selector,name,(unsigned)cls,class_name,(unsigned)caller);
}
static int lookup_miss_install(void){
 uintptr_t pc=mod.load_addr+0x227784,v=mod.patch_head;
 if(v<mod.patch_base||v-mod.patch_base>mod.patch_size||mod.patch_size-(v-mod.patch_base)<8||(v&3))return 0;
 int64_t d=(int64_t)v-(int64_t)(pc+8);
 if(*(uint32_t*)pc!=0xe59f0010||*(uint32_t*)(pc+0x18)!=0x003df490||d< -33554432||d>33554428||(d&3))return 0;
 lookup_miss_resume=pc+4;
 uint32_t veneer[2]={0xe51ff004,(uint32_t)(uintptr_t)&lookup_miss_entry};
 uint32_t branch=0xea000000|((uint32_t)(d/4)&0xffffff);
 memcpy((void*)v,veneer,8);memcpy((void*)pc,&branch,4);mod.patch_head+=8;
 kuKernelFlushCaches((void*)v,8);so_flush_caches(&mod);report("LOOKUP miss probe installed");return 1;
}

/* Original UIImage has no getZImg implementation. Select existing CGImage path. */
static int texture_compat_install(void){
 uintptr_t pc=mod.load_addr+0x355bc0;
 const uint32_t expected[]={0xe1a00004,0xe1a01006,0xebfb46f5,0xe1a02000,0xe1a00004,0xe1a01006,0xe12fff32,0xe3500000,0x0a000020};
 if(memcmp((void*)pc,expected,sizeof expected)!=0)return 0;
 /* Branch before lookup; r5 retains CGImage, as in original fallback. */
 uint32_t branch=0xea000028;
 memcpy((void*)pc,&branch,4);so_flush_caches(&mod);
 report("TEXTURE compatibility: original CGImage fallback selected");return 1;
}

extern void sprite_dict(void); uintptr_t sprite_resume_dict;
extern void sprite_filetex(void); uintptr_t sprite_resume_filetex;
extern void sprite_file(void); uintptr_t sprite_resume_file;
extern void sprite_add(void); uintptr_t sprite_resume_add;
extern void sprite_find(void); uintptr_t sprite_resume_find;
extern void sprite_find_end(void);
static unsigned sprite_counts[5], sprite_hits, sprite_misses;
void sprite_log(unsigned unused,unsigned kind,uintptr_t self,uintptr_t arg,uintptr_t caller,uintptr_t extra){
 (void)unused;
 unsigned n=++sprite_counts[kind];
 if(n<=100 || n%100==0) report("SPRITE kind=%u n=%u frame=%d self=%08x arg=%08x extra=%08x caller=%08x",kind,n,objc_probe_frame,(unsigned)self,(unsigned)arg,(unsigned)extra,(unsigned)caller);
}
void sprite_return_log(uintptr_t result){
 if(result)++sprite_hits;else ++sprite_misses;
 if(sprite_hits+sprite_misses<=100 || !result)report("SPRITE FIND result=%08x hits=%u misses=%u frame=%d",(unsigned)result,sprite_hits,sprite_misses,objc_probe_frame);
}
static int sprite_install(void){
 const uint32_t offsets[]={0x353968,0x354700,0x3549a8,0x354c20,0x355520,0x3555d8};
 const uint32_t expected[]={0xe92d4ff0,0xe92d4ff0,0xe92d4ff0,0xe92d48f0,0xe92d49f0,0xe8bd89f0};
 const uintptr_t handlers[]={(uintptr_t)sprite_dict,(uintptr_t)sprite_filetex,(uintptr_t)sprite_file,(uintptr_t)sprite_add,(uintptr_t)sprite_find,(uintptr_t)sprite_find_end};
 uintptr_t *resumes[]={&sprite_resume_dict,&sprite_resume_filetex,&sprite_resume_file,&sprite_resume_add,&sprite_resume_find,NULL};
 uintptr_t v=mod.patch_head;
 if(v<mod.patch_base || v-mod.patch_base>mod.patch_size || mod.patch_size-(v-mod.patch_base)<48 || (v&3))return 0;
 for(unsigned i=0;i<6;i++){
 uintptr_t pc=mod.load_addr+offsets[i]; int64_t d=(int64_t)(v+8*i)-(int64_t)(pc+8);
 if(*(uint32_t*)pc!=expected[i] || d< -33554432 || d>33554428 || (d&3))return 0;
 }
 for(unsigned i=0;i<6;i++){
 uintptr_t pc=mod.load_addr+offsets[i],at=v+8*i; int64_t d=(int64_t)at-(int64_t)(pc+8);
 uint32_t veneer[]={0xe51ff004,(uint32_t)handlers[i]},branch=0xea000000|((uint32_t)(d/4)&0xffffff);
 if(resumes[i])*resumes[i]=pc+4;
 memcpy((void*)at,veneer,8);memcpy((void*)pc,&branch,4);
 }
 mod.patch_head+=48;kuKernelFlushCaches((void*)v,48);so_flush_caches(&mod);
 report("SPRITE probes installed: 0=dict 1=file+texture 2=file 3=add 4=find");return 1;
}

static void ce_observe(uintptr_t receiver);
static int ck_observe(uintptr_t receiver);
static int ad_observe(uintptr_t receiver);
/* AF: capture the scroll view created by showAchievements, not other lists. */
static uintptr_t af_title,af_scroll,ah_selected,ah_container;
static int ah_valid;
static float ah_box[4],ah_view[4];
static int af_open,af_seen=-100,af_axis;
static void af_reset(void){af_title=af_scroll=ah_selected=ah_container=0;ah_valid=0;af_open=0;af_seen=-100;af_axis=0;}
static int af_live(unsigned frame){return af_open && af_scroll && (int)frame-af_seen<=2;}
typedef struct {float x,y;} af_point;
typedef af_point (__attribute__((pcs("aapcs"))) *af_get)(void*,void*);
typedef void (__attribute__((pcs("aapcs"))) *af_set)(void*,void*,af_point);
static void af_move(int dir,unsigned frame){
 if(!af_live(frame)||*(uint32_t*)af_scroll!=mod.load_addr+0x6d8500)return;
 void *v=(void*)af_scroll;
 af_point p=((af_get)(mod.load_addr+0x493580))(v,(void*)(mod.load_addr+0x5e0912));
 af_point lo=((af_get)(mod.load_addr+0x493ed8))(v,(void*)(mod.load_addr+0x5d49d0));
 af_point hi=((af_get)(mod.load_addr+0x493ec8))(v,(void*)(mod.load_addr+0x5e0960));
 if(!isfinite(p.x)||!isfinite(p.y)||!isfinite(lo.y)||!isfinite(hi.y)||lo.y>hi.y)return;
 float old=p.y;p.y=fmaxf(lo.y,fminf(hi.y,p.y+dir*3.0f));
 if(p.y!=old)((af_set)(mod.load_addr+0x4931c4))(v,(void*)(mod.load_addr+0x5d4f70),p);
 if(frame%15==0 || af_axis!=dir)report("AF SCROLL frame=%u dir=%d old=%.2f new=%.2f min=%.2f max=%.2f",frame,dir,(double)old,(double)p.y,(double)lo.y,(double)hi.y);
 af_axis=dir;
}
static void af_close(unsigned frame){
 if(!af_live(frame)||!af_title||*(uint32_t*)af_title!=mod.load_addr+0x6c1bb0)return;
 uintptr_t t=af_title;af_reset();report("AF CLOSE frame=%u",frame);
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*))(mod.load_addr+0x45bc1c))((void*)t,(void*)(mod.load_addr+0x5def00));
}
static int ae_observe(uintptr_t receiver);
static unsigned cheat_enabled;
static int coins_enabled(void){return (cheat_enabled&2u)!=0;}
static uintptr_t ae_forge,ae_buttons[5],ae_inv[5];
static int ag5_open,ag5_focus,ag52_left;
static int al4_amount[2]={10,1};
static void al4_adjust(int dir,int step){int *v=&al4_amount[ag5_focus];int n=*v+dir*step;*v=n<1?1:n>999999?999999:n;}
static int ag54_pending;
static uintptr_t ag52_button; static int ag52_seen=-100;
static int ae_seen=-100,ae_btn_seen[5],ae_tab=0,ae_modal;
static uintptr_t ak157_btn[2],ak157_inv[2];
static int ak157_seen[2]={-100,-100},ak157_focus;
static void ak157_reset(void){ak157_focus=0;for(int i=0;i<2;i++){ak157_btn[i]=ak157_inv[i]=0;ak157_seen[i]=-100;}}
static int ak157_kind(const char *n){if(!strcmp(n,"cancelBuyMenu:"))return 0;if(!strcmp(n,"confirmBuyHat:")||!strcmp(n,"confirmBuyCharm:")||!strcmp(n,"confirmBuyRing:"))return 1;return -1;}
static void ae_reset(void){ak157_reset();ag54_pending=0;ag5_open=ag5_focus=ag52_left=0;ag52_button=0;ag52_seen=-100;ae_forge=0;ae_seen=-100;ae_tab=ae_modal=0;for(int i=0;i<5;i++){ae_buttons[i]=ae_inv[i]=0;ae_btn_seen[i]=-100;}}
static int ae_live(unsigned frame){return ae_forge && (int)frame-ae_seen<=1;}

/* AG: use the active ForgeLayer scroll ivar, never a guessed touch. */
static uintptr_t ag_scroll;
static int ag_seen=-100,ag_axis;
static uintptr_t ag_active(void){
 if(!ae_forge || ae_tab<0 || ae_tab>3)return 0;
 return *(uint32_t*)(ae_forge+0xfc+4*ae_tab);
}
static void ag_move(int dir,unsigned frame){
 uintptr_t v=ag_active();
 if(!ae_live(frame)||ae_modal||!v||v!=ag_scroll||(int)frame-ag_seen>2||*(uint32_t*)v!=mod.load_addr+0x6d8500)return;
 af_point p=((af_get)(mod.load_addr+0x493580))((void*)v,(void*)(mod.load_addr+0x5e0912));
 af_point lo=((af_get)(mod.load_addr+0x493ed8))((void*)v,(void*)(mod.load_addr+0x5d49d0));
 af_point hi=((af_get)(mod.load_addr+0x493ec8))((void*)v,(void*)(mod.load_addr+0x5e0960));
 if(!isfinite(p.x)||!isfinite(p.y)||!isfinite(lo.y)||!isfinite(hi.y)||lo.y>hi.y)return;
 float old=p.y;p.y=fmaxf(lo.y,fminf(hi.y,p.y+dir*3.0f));
 if(p.y!=old)((af_set)(mod.load_addr+0x4931c4))((void*)v,(void*)(mod.load_addr+0x5d4f70),p);
 if(frame%15==0||ag_axis!=dir)report("AG SCROLL frame=%u tab=%d dir=%d old=%.2f new=%.2f min=%.2f max=%.2f",frame,ae_tab,dir,(double)old,(double)p.y,(double)lo.y,(double)hi.y);
 ag_axis=dir;
}
/* AG2: diagnostic enumeration of actual direct children, no purchases. */
typedef uintptr_t (__attribute__((pcs("aapcs"))) *ag2_obj)(void*,void*);
typedef uintptr_t (__attribute__((pcs("aapcs"))) *ag2_at)(void*,void*,unsigned);
typedef af_point (__attribute__((pcs("aapcs"))) *ag2_convert)(void*,void*,af_point);
static uintptr_t ag2_list,ag2_container,ag2_selected;
static int ag2_tab=-1,ag3_tag=-1;
static float ag3_box[4],ag3_view[4];
static int ag3_valid;
static int ag3_bounds(uintptr_t o,float w,float h,float *r){
 if(!isfinite(w)||!isfinite(h)||w<=0||h<=0||w>10000||h>10000)return 0;
 af_point q[4]={{0,0},{w,0},{0,h},{w,h}};
 for(int j=0;j<4;j++){q[j]=((ag2_convert)(mod.load_addr+0x332688))((void*)o,(void*)(mod.load_addr+0x5beac0),q[j]);if(!isfinite(q[j].x)||!isfinite(q[j].y))return 0;}
 r[0]=r[2]=q[0].x;r[1]=r[3]=q[0].y;
 for(int j=1;j<4;j++){r[0]=fminf(r[0],q[j].x);r[1]=fminf(r[1],q[j].y);r[2]=fmaxf(r[2],q[j].x);r[3]=fmaxf(r[3],q[j].y);}return 1;
}
static void ag2_scan(int dir,unsigned frame){
 ag3_valid=0;
 if(!ae_live(frame)||ae_modal||ae_tab<0||ae_tab>3)return;
 uintptr_t v=ag_active();if(!v||v!=ag_scroll||(int)frame-ag_seen>2||*(uint32_t*)v!=mod.load_addr+0x6d8500)return;
 uintptr_t c=*(uint32_t*)(v+0xf0);if(!c)return;
 uintptr_t a=((ag2_obj)(mod.load_addr+0x332e30))((void*)c,(void*)(mod.load_addr+0x5b630f));
 if(!a||*(uint32_t*)a!=mod.load_addr+0x690ca0)return;
 unsigned n=((ag2_obj)(mod.load_addr+0x37932c))((void*)a,(void*)(mod.load_addr+0x5910ff));if(n>4096)return;
 int changed=v!=ag2_list||c!=ag2_container||ae_tab!=ag2_tab;
 if(changed){ag2_list=v;ag2_container=c;ag2_tab=ae_tab;ag2_selected=0;ag3_tag=-1;}
 uintptr_t top=0,cur=0,up=0,down=0;float ty=-1e9f,cy=0,uy=1e9f,dy=-1e9f;unsigned count=0;
 for(unsigned i=0;i<n;i++){
 uintptr_t o=((ag2_at)(mod.load_addr+0x37937c))((void*)a,(void*)(mod.load_addr+0x5911d5),i);
 if(!o||*(uint32_t*)o!=mod.load_addr+0x66d100||*(uint32_t*)(o+0xd4)!=c||*(int*)(o+0xd8)==900)continue;
 float y=*(float*)(o+0x14);if(!isfinite(y))continue;count++;
 if(y>ty){ty=y;top=o;}if(o==ag2_selected||(!cur&&*(int*)(o+0xd8)==ag3_tag)){cur=o;cy=y;}
 }
 if(!cur){cur=top;cy=ty;}if(!cur)return;
 if(dir)for(unsigned i=0;i<n;i++){
 uintptr_t o=((ag2_at)(mod.load_addr+0x37937c))((void*)a,(void*)(mod.load_addr+0x5911d5),i);
 if(!o||*(uint32_t*)o!=mod.load_addr+0x66d100||*(uint32_t*)(o+0xd4)!=c||*(int*)(o+0xd8)==900)continue;
 float y=*(float*)(o+0x14);if(y>cy&&y<uy){uy=y;up=o;}if(y<cy&&y>dy){dy=y;down=o;}}
 if(dir<0&&up)cur=up;if(dir>0&&down)cur=down;
 ag2_selected=cur;ag3_tag=*(int*)(cur+0xd8);
 float *wh=(float*)(cur+0x40),*vw=(float*)(v+0x124);
 if(!ag3_bounds(v,vw[0],vw[1],ag3_view)||!ag3_bounds(cur,wh[0],wh[1],ag3_box))return;
 if(dir||changed){
 float delta=0;if(ag3_box[1]<ag3_view[1])delta=ag3_view[1]-ag3_box[1];else if(ag3_box[3]>ag3_view[3])delta=ag3_view[3]-ag3_box[3];
 float scale=(ag3_view[3]-ag3_view[1])/vw[1];
 if(delta&&scale>0){af_point p=((af_get)(mod.load_addr+0x493580))((void*)v,(void*)(mod.load_addr+0x5e0912));af_point lo=((af_get)(mod.load_addr+0x493ed8))((void*)v,(void*)(mod.load_addr+0x5d49d0));af_point hi=((af_get)(mod.load_addr+0x493ec8))((void*)v,(void*)(mod.load_addr+0x5e0960));if(isfinite(p.x)&&isfinite(p.y)&&isfinite(lo.y)&&isfinite(hi.y)&&lo.y<=hi.y){p.y=fmaxf(lo.y,fminf(hi.y,p.y+delta/scale));((af_set)(mod.load_addr+0x4931c4))((void*)v,(void*)(mod.load_addr+0x5d4f70),p);}}
 report("AG3 SELECT frame=%u tab=%d count=%u tag=%d obj=%08x delta=%.2f",frame,ae_tab,count,ag3_tag,(unsigned)cur,(double)delta);
 }
 ag3_valid=ag3_bounds(cur,wh[0],wh[1],ag3_box);
}
static void ah_scan(int dir,unsigned frame){
 ah_valid=0;
 if(!af_live(frame))return;
 uintptr_t v=af_scroll;if(!v||*(uint32_t*)v!=mod.load_addr+0x6d8500)return;
 uintptr_t c=*(uint32_t*)(v+0xf0);if(!c)return;
 uintptr_t a=((ag2_obj)(mod.load_addr+0x332e30))((void*)c,(void*)(mod.load_addr+0x5b630f));
 if(!a||*(uint32_t*)a!=mod.load_addr+0x690ca0)return;
 unsigned n=((ag2_obj)(mod.load_addr+0x37932c))((void*)a,(void*)(mod.load_addr+0x5910ff));if(n>4096)return;
 int changed=c!=ah_container;
 if(changed){ah_container=c;ah_selected=0;}
 uintptr_t top=0,cur=0,up=0,down=0;float ty=-1e9f,cy=0,uy=1e9f,dy=-1e9f;unsigned count=0;
 for(unsigned i=0;i<n;i++){
 uintptr_t o=((ag2_at)(mod.load_addr+0x37937c))((void*)a,(void*)(mod.load_addr+0x5911d5),i);
 if(!o||*(uint32_t*)o!=mod.load_addr+0x66d100||*(uint32_t*)(o+0xd4)!=c)continue;
 float y=*(float*)(o+0x14);if(!isfinite(y))continue;count++;
 if(y>ty){ty=y;top=o;}if(o==ah_selected){cur=o;cy=y;}
 }
 if(!cur){cur=top;cy=ty;}if(!cur)return;
 if(dir)for(unsigned i=0;i<n;i++){
 uintptr_t o=((ag2_at)(mod.load_addr+0x37937c))((void*)a,(void*)(mod.load_addr+0x5911d5),i);
 if(!o||*(uint32_t*)o!=mod.load_addr+0x66d100||*(uint32_t*)(o+0xd4)!=c)continue;
 float y=*(float*)(o+0x14);if(y>cy&&y<uy){uy=y;up=o;}if(y<cy&&y>dy){dy=y;down=o;}}
 if(dir<0&&up)cur=up;if(dir>0&&down)cur=down;
 ah_selected=cur;
 float *wh=(float*)(cur+0x40),*vw=(float*)(v+0x124);
 if(!ag3_bounds(v,vw[0],vw[1],ah_view)||!ag3_bounds(cur,wh[0],wh[1],ah_box))return;
 if(dir||changed){
 float delta=0;if(ah_box[1]<ah_view[1])delta=ah_view[1]-ah_box[1];else if(ah_box[3]>ah_view[3])delta=ah_view[3]-ah_box[3];
 float scale=(ah_view[3]-ah_view[1])/vw[1];
 if(delta&&scale>0){af_point p=((af_get)(mod.load_addr+0x493580))((void*)v,(void*)(mod.load_addr+0x5e0912));af_point lo=((af_get)(mod.load_addr+0x493ed8))((void*)v,(void*)(mod.load_addr+0x5d49d0));af_point hi=((af_get)(mod.load_addr+0x493ec8))((void*)v,(void*)(mod.load_addr+0x5e0960));if(isfinite(p.x)&&isfinite(p.y)&&isfinite(lo.y)&&isfinite(hi.y)&&lo.y<=hi.y){p.y=fmaxf(lo.y,fminf(hi.y,p.y+delta/scale));((af_set)(mod.load_addr+0x4931c4))((void*)v,(void*)(mod.load_addr+0x5d4f70),p);}}
 report("AH SELECT frame=%u count=%u obj=%08x delta=%.2f",frame,count,(unsigned)cur,(double)delta);
 }
 ah_valid=ag3_bounds(cur,wh[0],wh[1],ah_box);
}
/* AG4: invoke original ForgeLayer delegate with the selected cell's
 * parent-local center. Never activate a hidden/offscreen selection. */
static void ag4_activate(unsigned frame){
 if(!ae_live(frame)||ae_modal||!ag3_valid||ae_tab<0||ae_tab>3||ag2_tab!=ae_tab||ag2_list!=ag_active()||!ag2_selected)return;
 uintptr_t o=ag2_selected,v=ag2_list,c=ag2_container;
 if(!c||*(uint32_t*)(v+0xf0)!=c||*(uint32_t*)o!=mod.load_addr+0x66d100||*(uint32_t*)(o+0xd4)!=c||*(int*)(o+0xd8)!=ag3_tag||ag3_tag>=900)return;
 float gx=(ag3_box[0]+ag3_box[2])*0.5f,gy=(ag3_box[1]+ag3_box[3])*0.5f;
 if(gx<=ag3_view[0]||gx>=ag3_view[2]||gy<=ag3_view[1]||gy>=ag3_view[3]){report("AG4 REJECT frame=%u offscreen tag=%d",frame,ag3_tag);return;}
 /* The original handler compares point.y with the cell position and height. */
 af_point q={*(float*)(o+0x10)+*(float*)(o+0x40)*0.5f,*(float*)(o+0x14)+*(float*)(o+0x44)*0.5f};
 if(!isfinite(q.x)||!isfinite(q.y))return;
 static const uintptr_t fn[]={0x3e0278,0x3e73f0,0x3eb274,0x3eefd0};
 static const uintptr_t sel[]={0x5d49b0,0x5d4550,0x5d4170,0x5d4a70};
 report("AG4 ACTIVATE frame=%u tab=%d tag=%d obj=%08x point=%.2f,%.2f",frame,ae_tab,ag3_tag,(unsigned)o,(double)q.x,(double)q.y);
 ag3_valid=0;
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*,void*,af_point))(mod.load_addr+fn[ae_tab]))((void*)ae_forge,(void*)(mod.load_addr+sel[ae_tab]),(void*)v,q);
}
static int ad_reward,ad_focus,ad_success,ad_next_pending,ad_shop;
static uintptr_t ad_map;
static uintptr_t ad_obj[5],ad_inv[5];
static int ad_seen[5]={-100,-100,-100,-100,-100};
static void ad_reset(void){ad_reward=ad_focus=ad_success=ad_next_pending=ad_shop=0;ad_map=0;for(int i=0;i<5;i++){ad_obj[i]=ad_inv[i]=0;ad_seen[i]=-100;}}

static int ck_screen,ck_focus;
static int ck_hints=1;
static uintptr_t ck_target;
static int ck_open_frame=-100;
static struct timeval ck_open_time;
static int cheat_ready(void){struct timeval now;gettimeofday(&now,NULL);return ck_screen==2 && ((int64_t)(now.tv_sec-ck_open_time.tv_sec)*1000000+now.tv_usec-ck_open_time.tv_usec)>=1000000;}
typedef uintptr_t (__attribute__((pcs("aapcs"))) *bo_get)(void*,void*);
/* AI: live native Endless menu items, never synthesize a sender. */
static uintptr_t ai_title,ai_selected,ai_menu;
static int ai_menu_seen=-100;
static int ai_mode=-1,ai_open,ai_changed=-100;
static const char *ai_names[]={"choosedEasyMode:","choosedNormalMode:","choosedHardMode:","closeLevelChooseMenu:","choosenLevel:"};
static const uintptr_t ai_imp[]={0x45d2ec,0x45dc48,0x45e5a4,0x461dec,0x4616c0};
static struct {uintptr_t b;int kind,seen;float r[4];} ai_items[64];
static void ai_reset(void){ai_title=ai_selected=ai_menu=0;ai_menu_seen=-100;ai_open=0;ai_mode=-1;memset(ai_items,0,sizeof ai_items);}
static int ai_match(uintptr_t b,uintptr_t *sel){
 if(!b||!ai_title)return -1;uintptr_t c=*(uint32_t*)b;
 if(c!=mod.load_addr+0x6a3a00&&c!=mod.load_addr+0x6c0ec0)return -1;
 uintptr_t inv=*(uint32_t*)(b+0x1b8);if(!inv||*(uint32_t*)inv!=mod.load_addr+0x61e960)return -1;
 if(((bo_get)(mod.load_addr+0x268ae4))((void*)inv,NULL)!=ai_title)return -1;
 *sel=((bo_get)(mod.load_addr+0x268a34))((void*)inv,NULL);
 for(int i=0;i<5;i++)if(!strcmp(elf_name(*sel),ai_names[i]))return i;return -1;
}
static void ai_observe(uintptr_t b){
 if(!ai_open)return;uintptr_t sel;int k=ai_match(b,&sel);if(k<0)return;
 if(k==4){uintptr_t parent=*(uint32_t*)(b+0xd4);for(int depth=0;parent&&depth<8;depth++){if(*(uint32_t*)parent==mod.load_addr+0x6b7930 || *(uint32_t*)parent==mod.load_addr+0x69f580){if(ai_menu!=parent)report("AI4 MENU obj=%08x class=%08x",(unsigned)parent,(unsigned)(*(uint32_t*)parent-mod.load_addr));ai_menu=parent;ai_menu_seen=objc_probe_frame;break;}uintptr_t next=*(uint32_t*)(parent+0xd4);if(next==parent)break;parent=next;}}
 int slot=-1;for(int i=0;i<64;i++){if(ai_items[i].b==b){slot=i;break;}if(slot<0&&(!ai_items[i].b||objc_probe_frame-ai_items[i].seen>2))slot=i;}
 if(slot<0)return;float r[4];if(!ag3_bounds(b,*(float*)(b+0x40),*(float*)(b+0x44),r))return;
 if(ai_items[slot].b!=b||objc_probe_frame-ai_items[slot].seen>2)report("AI ITEM frame=%d kind=%d obj=%08x tag=%d bounds=%.1f,%.1f,%.1f,%.1f",objc_probe_frame,k,(unsigned)b,*(int*)(b+0xd8),(double)r[0],(double)r[1],(double)r[2],(double)r[3]);
 ai_items[slot].b=b;ai_items[slot].kind=k;ai_items[slot].seen=objc_probe_frame;memcpy(ai_items[slot].r,r,sizeof r);
}
static int ai_live(int i,unsigned f){return ai_items[i].b&&(int)f-ai_items[i].seen<=1;}
static int ai_call(int i,unsigned f){
 if(i<0||!ai_live(i,f))return 0;uintptr_t b=ai_items[i].b,sel;int k=ai_match(b,&sel);if(k!=ai_items[i].kind||k<0)return 0;
 uintptr_t c=*(uint32_t*)b;if(!(*(uint8_t*)(b+(c==mod.load_addr+0x6a3a00?0x1c0:0x1bc))&1))return 0;
 uintptr_t target=ai_title;if(*(uint32_t*)target!=mod.load_addr+0x6c1bb0)return 0;
 report("AI CALL frame=%u selector=%s sender=%08x",f,ai_names[k],(unsigned)b);
 if(k<3){ai_mode=k;ai_selected=0;ai_changed=f;memset(ai_items,0,sizeof ai_items);}else if(k==3)ai_reset();
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*,void*))(mod.load_addr+ai_imp[k]))((void*)target,(void*)sel,(void*)b);return 1;
}
static void ai_poll(unsigned pressed,unsigned f){
 if(pressed&SCE_CTRL_CIRCLE){for(int i=0;i<64;i++)if(ai_live(i,f)&&ai_items[i].kind==3){ai_call(i,f);break;}return;}
 if(!pressed)return;
 if(!ai_menu||(int)f-ai_menu_seen>2){report("AI4 NO MENU frame=%u",f);return;}
 uintptr_t cls=*(uint32_t*)ai_menu;int line=cls==mod.load_addr+0x6b7930;
 if(!line&&cls!=mod.load_addr+0x69f580)return;
 int idx=*(int*)(ai_menu+(line?0xec:0xf4));int enabled=*(uint8_t*)(ai_menu+(line?0xeb:0x104))&1;
 report("AI4 INPUT frame=%u index=%d enabled=%d class=%08x",f,idx,enabled,(unsigned)(cls-mod.load_addr));
 if(idx<0||idx>3||!enabled)return;
 int dir=!!(pressed&SCE_CTRL_RIGHT)-!!(pressed&SCE_CTRL_LEFT);
 if(dir){if(idx+dir<0||idx+dir>3)return;
 if(line&&*(uint32_t*)(mod.load_addr+0x416af4)==0xe92d4830){((void (__attribute__((pcs("aapcs"))) *)(void*,void*,int))(mod.load_addr+0x416af4))((void*)ai_menu,NULL,idx+dir);}
 else if(!line){uintptr_t off=dir>0?0x3c7ef0:0x3c7d68;if(*(uint32_t*)(mod.load_addr+off)==0xe92d49f0)((void (__attribute__((pcs("aapcs"))) *)(void*,void*))(mod.load_addr+off))((void*)ai_menu,NULL);}
 report("AI4 MOVE frame=%u index=%d->%d",f,idx,*(int*)(ai_menu+(line?0xec:0xf4)));return;}
 if(!ai_title||*(uint32_t*)ai_title!=mod.load_addr+0x6c1bb0)return;
 int cur=-1;for(int i=0;i<64;i++)if(ai_live(i,f)&&ai_items[i].kind==4&&*(int*)(ai_items[i].b+0xd8)==idx){cur=i;break;}
 if(cur<0)return;
 dir=!!(pressed&SCE_CTRL_RTRIGGER)-!!(pressed&SCE_CTRL_LTRIGGER);
 if(dir){int mode=*(int*)(ai_title+0x104+4*idx),next=mode+dir;if(mode<0||mode>2||next<0||next>2)return;
 float *r=ai_items[cur].r;int best=-1;float dist=1e9f;
 for(int i=0;i<64;i++)if(ai_live(i,f)&&ai_items[i].kind==next){float *q=ai_items[i].r;float x=(q[0]+q[2])*.5f;if(x<r[0]||x>r[2])continue;float d=x-(r[0]+r[2])*.5f;if(d<0)d=-d;if(d<dist){dist=d;best=i;}}
 if(best>=0){report("AI4 MODE frame=%u map=%d mode=%d->%d",f,idx,mode,next);ai_call(best,f);}return;}
 if((pressed&SCE_CTRL_CROSS)&&((int)f-ai_changed>2)){report("AI4 START frame=%u map=%d",f,idx);ai_call(cur,f);}
}
static void ca_observe(uintptr_t receiver);
static void bo_observe(uintptr_t receiver);
static void bp_observe(uintptr_t receiver);
static int bp_paused;
static int bt_probe,bt_touch_trace;
static int bs_focus=1,bs_seen[3]={-100,-100,-100};
static uintptr_t bs_button[3],bs_inv[3];
static uintptr_t az_group;
static int az_seen=-100,az_hide,az_direct;
static int be_visit_seen=-100;
static int bf_result;
static uintptr_t bf_result_group;
extern void az_visit_entry(void);
uintptr_t az_visit_resume;
int az_visit_skip(uintptr_t receiver){
 if(ae_observe(receiver))return 1;
 if(ad_observe(receiver))return 1;
 if(ck_observe(receiver))return 1;
 ce_observe(receiver);
 ai_observe(receiver);
 ca_observe(receiver);
 bo_observe(receiver);
 if(bp_paused)bp_observe(receiver);
 if(receiver && receiver==az_group)be_visit_seen=objc_probe_frame;
 if(!az_hide || !receiver)return 0;
 uintptr_t cls=*(uint32_t*)receiver;
 if(!mapped(cls)||!mapped(cls+12))return 0;
 uintptr_t name=*(uint32_t*)(cls+8);
 if(!mapped(name)||!mapped(name+63))return 0;
 if(strcmp((char*)name,"CCSprite") && strcmp((char*)name,"ButtonGroupNoBatch"))return 0;
 float xy[2],wh[2];memcpy(xy,(void*)(receiver+0x10),8);memcpy(wh,(void*)(receiver+0x40),8);
 int hide=(receiver==az_group && !strcmp((char*)name,"ButtonGroupNoBatch"));
 if(!strcmp((char*)name,"CCSprite") && xy[1]==20.0f){
  hide |= (wh[0]==44 && wh[1]==44 && (xy[0]==22 || xy[0]==67));
  hide |= (wh[0]==48 && wh[1]==48 && (xy[0]==-305 || xy[0]==-262));
 }
 if(hide && objc_probe_frame%120==0)report("BD HIDE frame=%d obj=%08x class=%s pos=%.2f,%.2f",objc_probe_frame,(unsigned)receiver,(char*)name,(double)xy[0],(double)xy[1]);
 return hide;
}
static int az_install(void){
 uintptr_t pc=mod.load_addr+0x3309d8,v=mod.patch_head;
 int64_t delta=(int64_t)v-(int64_t)(pc+8);
 if(v<mod.patch_base || v-mod.patch_base>mod.patch_size || mod.patch_size-(v-mod.patch_base)<8 || (v&3) || delta< -33554432 || delta>33554428 || (delta&3) || *(uint32_t*)pc!=0xe92d4ff0 || *(uint32_t*)(mod.load_addr+0x6711ac)!=0x10 || *(uint32_t*)(mod.load_addr+0x6711cc)!=0x40 || *(uint32_t*)(mod.load_addr+0x6b86d4)!=0x1c0 || *(uint32_t*)(mod.load_addr+0x6b8728)!=0x214)return 0;
 uint32_t veneer[]={0xe51ff004,(uint32_t)(uintptr_t)az_visit_entry},branch=0xea000000|((uint32_t)(delta/4)&0xffffff);
 az_visit_resume=pc+4;memcpy((void*)v,veneer,8);memcpy((void*)pc,&branch,4);mod.patch_head+=8;kuKernelFlushCaches((void*)v,8);so_flush_caches(&mod);return 1;
}
/* Direct input is consumed only at a live Player update dispatch, never via a cached receiver. */
static int bh_direct=1;
static int bk_enabled,bk_ready,bk_request,bk_busy,bk_neutral=1;
static uintptr_t bk_map;
static int bn_probe;
static uintptr_t bo_button,bo_inv,bo_map;
static int bo_seen=-100;

static int bo_match(uintptr_t button,uintptr_t *inv_out){
 if(!button || *(uint32_t*)button!=mod.load_addr+0x6a3a00 || !(*(uint8_t*)(button+0x1c0)&1))return 0;
 uintptr_t inv=*(uint32_t*)(button+0x1b8);
 if(!inv || *(uint32_t*)inv!=mod.load_addr+0x61e960)return 0;
 uintptr_t target=((bo_get)(mod.load_addr+0x268ae4))((void*)inv,NULL);
 uintptr_t sel=((bo_get)(mod.load_addr+0x268a34))((void*)inv,NULL);
 if(target!=bk_map || strcmp(elf_name(sel),"nextMessage:"))return 0;
 *inv_out=inv;return 1;
}
/* CA2: use live, enabled original menu sprites only. */
static const char *ca_names[]={"commandStart:","commandMissions:","commandShop:","commandAchievements:","commandOptions:","commandCredits:"};
static uintptr_t ca_buttons[6],ca_targets[6];
static int ca_frames[6]={-100,-100,-100,-100,-100,-100},ca_focus;
static int ca_match(uintptr_t receiver,uintptr_t *target_out){
 if(!receiver || *(uint32_t*)receiver!=mod.load_addr+0x6c0ec0 || !(*(uint8_t*)(receiver+0x1bc)&1))return -1;
 uintptr_t inv=*(uint32_t*)(receiver+0x1b8);
 if(!inv || *(uint32_t*)inv!=mod.load_addr+0x61e960)return -1;
 uintptr_t target=((bo_get)(mod.load_addr+0x268ae4))((void*)inv,NULL);
 if(!target || *(uint32_t*)target!=mod.load_addr+0x6c1bb0)return -1;
 const char *sel=elf_name(((bo_get)(mod.load_addr+0x268a34))((void*)inv,NULL));
 for(int j=0;j<6;j++)if(!strcmp(sel,ca_names[j])){*target_out=target;return j;}
 return -1;
}
static void ca_observe(uintptr_t receiver){
 if(az_direct || bp_paused)return;
 uintptr_t target;int j=ca_match(receiver,&target);if(j<0)return;
 if(ca_buttons[j]!=receiver || objc_probe_frame-ca_frames[j]>2)report("CA2 READY frame=%d option=%s button=%08x",objc_probe_frame,ca_names[j],(unsigned)receiver);
 ca_buttons[j]=receiver;ca_targets[j]=target;ca_frames[j]=objc_probe_frame;
}
static int ca_live(int j,unsigned frame){return ca_buttons[j] && (int)frame-ca_frames[j]<=2;}
typedef void (__attribute__((pcs("aapcs"))) *cb_action)(void*,void*);
static int cc_menu_seen=-100;
static int ca_poll(unsigned pressed,unsigned frame){
 uintptr_t menu=0;int count=0;
 for(int j=0;j<6;j++)if(ca_live(j,frame)){
  uintptr_t target=0,b=ca_buttons[j];if(ca_match(b,&target)!=j)continue;
  uintptr_t parent=*(uint32_t*)(b+0xd4);
  if(!parent || *(uint32_t*)parent!=mod.load_addr+0x69f580)continue;
  if(menu && menu!=parent)return 0;
  menu=parent;count++;
 }
 if(!menu || count<2 || !(*(uint8_t*)(menu+0x104)&1))return 0;
 cc_menu_seen=frame;aa_intro_done=1;
 if(!aj_menu_logged){aj_menu_logged=1;aj_stage("MAIN_MENU");aj_booting=0;
  if(!aj_diagnostic){const uintptr_t offsets[]={0x6c1bb0,0x6d8500,0x6a69c0,0x6b8900,0x6d3490,0,0};
   for(unsigned j=1;j<7;j++)ak6_dispatch_classes[j]=offsets[j]?mod.load_addr+offsets[j]:0;
   ak6_dispatch_classes[0]=mod.load_addr+offsets[0];
   report("AK6 DISPATCH fast filter enabled");}
 }
 if(frame%60==0){int index=*(int*)(menu+0xf4);report("CC MENU frame=%u index=%d",frame,index);for(int j=0;j<6;j++)if(ca_live(j,frame)){float xy[2],wh[2];memcpy(xy,(void*)(ca_buttons[j]+0x10),8);memcpy(wh,(void*)(ca_buttons[j]+0x40),8);report("CC GEOMETRY option=%s pos=%.2f,%.2f size=%.2f,%.2f",ca_names[j],(double)xy[0],(double)xy[1],(double)wh[0],(double)wh[1]);}}
 int dir=(!!(pressed&(SCE_CTRL_RIGHT|SCE_CTRL_DOWN)))-(!!(pressed&(SCE_CTRL_LEFT|SCE_CTRL_UP)));
 if(dir){uintptr_t off=dir>0?0x3c7ef0:0x3c7d68;
  if(*(uint32_t*)(mod.load_addr+off)==0xe92d49f0){
   int before=*(int*)(menu+0xf4);
   ((cb_action)(mod.load_addr+off))((void*)menu,NULL);
   report("CB SCROLL frame=%u dir=%d index=%d->%d",frame,dir,before,*(int*)(menu+0xf4));
  }
 }else if(pressed&SCE_CTRL_CROSS){
  if(*(uint32_t*)(mod.load_addr+0x3c8080)==0xe92d48f0 && *(uint32_t*)(mod.load_addr+0x3c75d0)==0xe92d48f0 && ((int (__attribute__((pcs("aapcs"))) *)(void*,void*))(mod.load_addr+0x3c8080))((void*)menu,NULL)){
   report("CB CONFIRM frame=%u index=%d",frame,*(int*)(menu+0xf4));
   for(int j=0;j<6;j++)ca_frames[j]=-100;
   uint64_t ak15_t=ck_logs?sceKernelGetProcessTimeWide():0;
   ((cb_action)(mod.load_addr+0x3c75d0))((void*)menu,NULL);
   if(ak15_t)report("AK15 CONFIRM frame=%u us=%llu",frame,(unsigned long long)(sceKernelGetProcessTimeWide()-ak15_t));
   report("CB CONFIRM RETURN frame=%u",frame);
  }else report("CB CONFIRM waiting frame=%u",frame);
 }
 return 1;
}
/* CF: observe mission layers; use original touch hit testing for activation. */
static int cf_world=-100,cf_levels=-100,cf_dialog=-100;
static int cf_layer,cf_focus,cf_pointer;
static int cj_scan=-100,cj_count,cj_page,cj_back_seen=-100;
static uintptr_t cj_back,cj_back_inv;
static int cj3_world_x=68,cj3_world_y=58,cj3_world_h=95;
static int cj_back_x=68,cj_back_y=58,cj_back_w=112,cj_back_h=95;
static uintptr_t cj_nodes[256];
static int cj_visible(void){int n=cj_count-cj_page*20;return n<0?0:n>20?20:n;}
static int cj_back_call(unsigned frame){
 if(!cj_back || (int)frame-cj_back_seen>1)return 0;
 uintptr_t b=cj_back,inv=cj_back_inv,cls=*(uint32_t*)b;
 if(cls!=mod.load_addr+0x6a3a00 && cls!=mod.load_addr+0x6c0ec0)return 0;
 if(!(*(uint8_t*)(b+(cls==mod.load_addr+0x6a3a00?0x1c0:0x1bc))&1) || *(uint32_t*)(b+0x1b8)!=inv || *(uint32_t*)inv!=mod.load_addr+0x61e960)return 0;
 if(strcmp(elf_name(((bo_get)(mod.load_addr+0x268a34))((void*)inv,NULL)),"closeMissionSubChooseMenu:"))return 0;
 report("CJ BACK native frame=%u",frame);
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*))(mod.load_addr+0x268b94))((void*)inv,NULL);return 1;
}
static uintptr_t cg_world_menu;
static int cg_world_seen=-100;
static uintptr_t ch2_world_class;
static int ch2_chain_frame=-100;
/* Options objects are accepted only when observed in the current scene. */
static uintptr_t ck_obj[4],ck_inv[4];
static int ck_seen[4]={-100,-100,-100,-100};
/* Same NSUserDefaults query used by original toogleHints: (0x4585bc). */
static void ck_read_hints(void){
 typedef void* (*lookup_class)(const char*,uint32_t);
 typedef void* (*lookup_imp)(void*,void*);
 typedef void* (*get_obj)(void*,void*);
 typedef unsigned char (*get_bool)(void*,void*,void*);
 void *cls=((lookup_class)(mod.load_addr+0x2247cc))((const char*)(mod.load_addr+0x59d3d3),0x8c129f9d);
 void *sel=*(void**)(mod.load_addr+0x6c400c);
 if(!cls||!sel)return;
 lookup_imp lookup=(lookup_imp)(mod.load_addr+0x2277a4);
 void *obj=((get_obj)lookup(cls,sel))(cls,sel);
 sel=*(void**)(mod.load_addr+0x6c3e38);
 if(obj&&sel)ck_hints=((get_bool)lookup(obj,sel))(obj,sel,(void*)(mod.load_addr+0x6c207c))!=0;
}
static int ck_observe(uintptr_t b){
 if(ck_screen!=2 || !b)return 0;
 uintptr_t cls=*(uint32_t*)b;
 if(cls!=mod.load_addr+0x69dc70 && cls!=mod.load_addr+0x6a3a00 && cls!=mod.load_addr+0x6c0ec0)return 0;
 uintptr_t inv=*(uint32_t*)(b+0x1b8);
 if(!inv || *(uint32_t*)inv!=mod.load_addr+0x61e960)return 0;
 uintptr_t target=((bo_get)(mod.load_addr+0x268ae4))((void*)inv,NULL);
 if(target!=ck_target)return 0;
 const char *sel=elf_name(((bo_get)(mod.load_addr+0x268a34))((void*)inv,NULL));
 if(!strcmp(sel,"configControl:"))return 1;
 int i=!strcmp(sel,"musicVolChange:")?0:!strcmp(sel,"sfxVolChange:")?1:!strcmp(sel,"toogleHints:")?2:!strcmp(sel,"toogleControl:")?3:-1;
 if(i<0)return 0;
 if(ck_obj[i]!=b || objc_probe_frame-ck_seen[i]>2)report("CK OBJECT index=%d obj=%08x pos=%f,%f size=%f,%f",i,(unsigned)b,(double)*(float*)(b+0x10),(double)*(float*)(b+0x14),(double)*(float*)(b+0x40),(double)*(float*)(b+0x44));
 if(i==2 && ck_obj[i]!=b)ck_read_hints();
 ck_obj[i]=b;ck_inv[i]=inv;ck_seen[i]=objc_probe_frame;
 return i==2 || i==3; /* draw port-owned checkbox instead */
}
static int ck_live(int i,unsigned frame){return ck_obj[i] && (int)frame-ck_seen[i]<=1;}
static void ck_close(void){
 if(!ck_target || *(uint32_t*)ck_target!=mod.load_addr+0x6c1bb0)return;
 int screen=ck_screen;ck_screen=0;
 report("CK CLOSE native screen=%d",screen);
 ((cb_action)(mod.load_addr+(screen==1?0x459ae4:0x4589d4)))((void*)ck_target,NULL);
}
static void ck_adjust(int i,int dir,unsigned frame){
 if(!ck_live(i,frame))return;
 uintptr_t b=ck_obj[i];if(*(uint32_t*)b!=mod.load_addr+0x69dc70)return;
 float v=*(float*)(b+0x1c0),w=*(float*)(b+0x40),h=*(float*)(b+0x44);
 uintptr_t knob=*(uint32_t*)(b+0x1c4);
 if(!(v>=0 && v<=1 && w>0 && w<240 && h>0 && h<160) || !knob)return;
 v+=dir*.05f;if(v<0)v=0;if(v>1)v=1;
 *(float*)(b+0x1c0)=v;
 typedef void (__attribute__((pcs("aapcs"))) *ck_position)(void*,void*,float,float);
 ((ck_position)(mod.load_addr+0x32e9f4))((void*)knob,NULL,v*w,h*.5f);
 typedef void (__attribute__((pcs("aapcs"))) *ck_callback)(void*,void*,void*);
 ((ck_callback)(mod.load_addr+(i?0x453fe4:0x453f0c)))((void*)ck_target,NULL,(void*)b);
 /* Original callback updates game data; Vita PCM mixer needs explicit gain. */
 pthread_mutex_lock(&music_lock);
 if(i)effects_volume=v;else music_volume=v;
 pthread_mutex_unlock(&music_lock);
 report("CK3 MIXER index=%d gain=%f",i,(double)v);
}
/* Observe the original result buttons, not guessed screen taps. */
/* Shop navigation uses only live original button invocations. */
static const char *ae_names[]={"changeTabToMain:","changeTabToEquip:","changeTabToAmulett:","changeTabToRing:","closeForge:"};
static int ae_observe(uintptr_t b){
 if(!b)return 0;
 uintptr_t cls=*(uint32_t*)b;
 if(cls==mod.load_addr+0x6a69c0){if(ae_forge!=b){ae_reset();ae_forge=b;report("AE SHOP LIVE frame=%d obj=%08x",objc_probe_frame,(unsigned)b);}ae_seen=objc_probe_frame;return 0;}
 if(!ae_live(objc_probe_frame) || (cls!=mod.load_addr+0x6a3a00 && cls!=mod.load_addr+0x6c0ec0))return 0;
 uintptr_t inv=*(uint32_t*)(b+0x1b8);if(!inv || *(uint32_t*)inv!=mod.load_addr+0x61e960)return 0;
 uintptr_t target=((bo_get)(mod.load_addr+0x268ae4))((void*)inv,NULL);if(!target)return 0;
 const char *name=elf_name(((bo_get)(mod.load_addr+0x268a34))((void*)inv,NULL));
 int buy=target==ae_forge?ak157_kind(name):-1;
 if(buy>=0 && (*(uint8_t*)(b+(cls==mod.load_addr+0x6a3a00?0x1c0:0x1bc))&1)){
  if(!ae_modal){ak157_reset();ae_modal=1;}
  if(ak157_btn[buy]!=b)report("AK157 BUTTON frame=%d index=%d selector=%s obj=%08x",objc_probe_frame,buy,name,(unsigned)b);
  ak157_btn[buy]=b;ak157_inv[buy]=inv;ak157_seen[buy]=objc_probe_frame;return 0;
 }
 if(!strcmp(name,"changeTabToIAP:") && target==ae_forge){ag52_button=b;ag52_seen=objc_probe_frame;return !coins_enabled();}
 for(int i=0;i<5;i++)if(!strcmp(name,ae_names[i]) && (i<4?target==ae_forge:(*(uint32_t*)target==mod.load_addr+0x6c1bb0 || *(uint32_t*)target==mod.load_addr+0x6b8900))){
 if(ae_buttons[i]!=b)report("AE BUTTON frame=%d index=%d selector=%s obj=%08x pos=%.2f,%.2f",objc_probe_frame,i,name,(unsigned)b,(double)*(float*)(b+0x10),(double)*(float*)(b+0x14));
 ae_buttons[i]=b;ae_inv[i]=inv;ae_btn_seen[i]=objc_probe_frame;return 0;}
 return 0;
}
/* Local development currency, no Android purchase callback. */
typedef int (__attribute__((pcs("aapcs"))) *ag5_get)(void*,void*);
typedef void (__attribute__((pcs("aapcs"))) *ag5_set)(void*,void*,int);
typedef void (__attribute__((pcs("aapcs"))) *ag5_void)(void*,void*);
static uintptr_t ag5_data(void){
 uintptr_t d=((bo_get)(mod.load_addr+0x3f7d68))((void*)(mod.load_addr+0x6ad910),(void*)(mod.load_addr+0x5d0b3c));
 report("AG52 DATA obj=%08x isa=%08x",(unsigned)d,d?(unsigned)*(uint32_t*)d:0);
 return d&&*(uint32_t*)d==mod.load_addr+0x6ad910?d:0;
}
static int ag5_balance(uintptr_t d,int i){return ((ag5_get)(mod.load_addr+(i?0x40a580:0x40a440)))((void*)d,(void*)(mod.load_addr+(i?0x5d353c:0x5d65fb)));}
/* Reproduce only the native balance-label update at 0x3f35e4..0x3f3770. */
static void ag53_refresh(uintptr_t d){
 typedef uintptr_t (__attribute__((pcs("aapcs"))) *lookup_t)(void*,void*);
 typedef uintptr_t (__attribute__((pcs("aapcs"))) *class_t)(const char*,uint32_t);
 typedef void* (__attribute__((pcs("aapcs"))) *fmt_t)(void*,void*,void*,int);
 typedef void (__attribute__((pcs("aapcs"))) *label_t)(void*,void*,void*);
 uintptr_t base=mod.load_addr;
 lookup_t lookup=(lookup_t)(base+0x2277a4);
 uintptr_t ns=((class_t)(base+0x2247cc))((const char*)(base+0x590547),0x36f3703d);
 uintptr_t fs=*(uint32_t*)(base+0x6a85e0+0x2a8),ss=*(uint32_t*)(base+0x6a85e0+0x25c);
 if(!ns||!fs||!ss||!ae_forge)return;
 uintptr_t imp=lookup((void*)ns,(void*)fs);if(!imp)return;
 for(int i=0;i<2;i++){
  uintptr_t label=*(uint32_t*)(ae_forge+0xf0+4*i);if(!label)continue;
  int value=ag5_balance(d,i);
  void* text=((fmt_t)imp)((void*)ns,(void*)fs,(void*)(base+0x6a6fa8),value);
  uintptr_t set=lookup((void*)label,(void*)ss);
  if(text&&set){((label_t)set)((void*)label,(void*)ss,text);report("AG53 REFRESH currency=%d value=%d label=%08x",i,value,(unsigned)label);}
 }
}
static void ag54_back(unsigned frame){
 ag5_open=0;ag52_left=1;ag54_pending=3;report("AG54 BACK frame=%u",frame);
}
static void ag54_tick(unsigned frame){
 if(!ag54_pending||ag5_open)return;
 if(!ae_live(frame)||ae_modal){ag54_pending=0;return;}
 uintptr_t d=ag5_data();if(d){report("AG54 SYNC frame=%u remaining=%d forge=%08x money=%d dm=%d",frame,ag54_pending,(unsigned)ae_forge,ag5_balance(d,0),ag5_balance(d,1));ag53_refresh(d);}
 --ag54_pending;
}
static void ag5_grant(unsigned frame){
 if(!coins_enabled()||!ag5_open||!ae_live(frame)||ae_modal)return;
 uintptr_t d=ag5_data();if(!d){report("AG5 REJECT GameData");return;}
 int i=ag5_focus,old=ag5_balance(d,i),add=al4_amount[i];
 if(old<0||old>2147483647-add){report("AG5 REJECT balance=%d",old);return;}
 ((ag5_set)(mod.load_addr+(i?0x40a588:0x40a448)))((void*)d,(void*)(mod.load_addr+(i?0x5d6782:0x5d6760)),old+add);
 int after=ag5_balance(d,i);if(after==old+add){((ag5_void)(mod.load_addr+0x407564))((void*)d,(void*)(mod.load_addr+0x5d4ac0));}
 if(after==old+add){ag53_refresh(d);report("AG53 AFTER SAVE currency=%d value=%d",i,ag5_balance(d,i));}
 report("AG5 GRANT frame=%u currency=%d old=%d new=%d expected=%d",frame,i,old,after,old+add);
}
static int ae_call(int i,unsigned frame){
 if(i<0||i>4)return 0;
 report("AE3 REQUEST frame=%u index=%d tab=%d modal=%d age=%d buttonAge=%d",frame,i,ae_tab,ae_modal,(int)frame-ae_seen,(int)frame-ae_btn_seen[i]);
 if(!ae_live(frame)||ae_modal||!ae_buttons[i]||(int)frame-ae_btn_seen[i]>1){report("AE3 REJECT state");return 0;}
 uintptr_t b=ae_buttons[i],inv=ae_inv[i],cls=*(uint32_t*)b;
 if((cls!=mod.load_addr+0x6a3a00 && cls!=mod.load_addr+0x6c0ec0)||*(uint32_t*)(b+0x1b8)!=inv||*(uint32_t*)inv!=mod.load_addr+0x61e960){report("AE3 REJECT object");return 0;}
 if(i==4 && !(*(uint8_t*)(b+(cls==mod.load_addr+0x6a3a00?0x1c0:0x1bc))&1)){report("AE3 REJECT close disabled");return 0;}
 uintptr_t target=((bo_get)(mod.load_addr+0x268ae4))((void*)inv,NULL),sel=((bo_get)(mod.load_addr+0x268a34))((void*)inv,NULL);
 if(!target||strcmp(elf_name(sel),ae_names[i])){report("AE3 REJECT selector");return 0;}
 static const uintptr_t fn[]={0x3dbbf8,0x3e5df8,0x3e9fd8,0x3eddd8};
 uintptr_t action;
 if(i<4){if(target!=ae_forge){report("AE3 REJECT target");return 0;}action=fn[i];ae_tab=i;}
 else {uintptr_t tc=*(uint32_t*)target;if(tc==mod.load_addr+0x6c1bb0)action=0x453810;else if(tc==mod.load_addr+0x6b8900)action=0x428314;else return 0;}
 report("AE CALL frame=%u selector=%s",frame,ae_names[i]);
 if(i==4){ad_shop=0;for(int j=0;j<5;j++)ad_seen[j]=-100;ae_reset();}
 uint64_t ak151_t=ak151_begin();
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*,void*))(mod.load_addr+action))((void*)target,(void*)sel,(void*)b);
 if(ak151_t)report("AK151 SHOP frame=%u tab=%d us=%llu",frame,i,(unsigned long long)(sceKernelGetProcessTimeWide()-ak151_t));return 1;
}
static int ak157_live(int i,unsigned frame){return ae_modal && ae_live(frame) && ak157_btn[i] && (int)frame-ak157_seen[i]>=0 && (int)frame-ak157_seen[i]<=1;}
static void ak157_call(int i,unsigned frame){
 if(!ak157_live(i,frame))return;
 uintptr_t b=ak157_btn[i],inv=ak157_inv[i],cls=*(uint32_t*)b;
 if((cls!=mod.load_addr+0x6a3a00 && cls!=mod.load_addr+0x6c0ec0)||!inv||*(uint32_t*)(b+0x1b8)!=inv||*(uint32_t*)inv!=mod.load_addr+0x61e960)return;
 if(!(*(uint8_t*)(b+(cls==mod.load_addr+0x6a3a00?0x1c0:0x1bc))&1))return;
 uintptr_t target=((bo_get)(mod.load_addr+0x268ae4))((void*)inv,NULL),sel=((bo_get)(mod.load_addr+0x268a34))((void*)inv,NULL);
 if(target!=ae_forge||!sel||ak157_kind(elf_name(sel))!=i)return;
 uintptr_t imp=((bo_get)(mod.load_addr+0x2277a4))((void*)target,(void*)sel);
 if(!imp||!mapped(imp&~1u))return;
 report("AK157 CALL frame=%u index=%d selector=%s",frame,i,elf_name(sel));
 ae_modal=0;ak157_reset();
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*,void*))imp)((void*)target,(void*)sel,(void*)b);
}
static int ad_observe(uintptr_t b){
 if(!ad_map || !bf_result || !b)return 0;
 uintptr_t cls=*(uint32_t*)b;
 if(cls!=mod.load_addr+0x6a3a00 && cls!=mod.load_addr+0x6c0ec0)return 0;
 uintptr_t inv=*(uint32_t*)(b+0x1b8);
 if(!inv || *(uint32_t*)inv!=mod.load_addr+0x61e960)return 0;
 if(((bo_get)(mod.load_addr+0x268ae4))((void*)inv,NULL)!=ad_map)return 0;
 const char *sel=elf_name(((bo_get)(mod.load_addr+0x268a34))((void*)inv,NULL));
 unsigned off=cls==mod.load_addr+0x6a3a00?0x1c0:0x1bc;
 if(!strcmp(sel,"twitterPressed:") || !strcmp(sel,"facebookPressed:")){
  if(*(uint8_t*)(b+off)&1)report("AD SOCIAL DISABLED frame=%d selector=%s",objc_probe_frame,sel);
  *(uint8_t*)(b+off)&=~1u;return 1;
 }
 int i=-1;
 if(!strcmp(sel,"restartPressed:"))i=0;
 else if(!strcmp(sel,"toTitlePressed:"))i=3;
 else if(!strcmp(sel,"startNextMissionPressed:"))i=4;
 else if(!strcmp(sel,"toStorePressed:")){
  /* Two buttons share this callback; distinguish by local vertical position. */
  i=(*(float*)(b+0x14)>0)?1:2;
  if(ad_obj[i] && ad_obj[i]!=b && ad_seen[i]==objc_probe_frame)i=3-i;
 }
 if(i<0 || !(*(uint8_t*)(b+off)&1))return 0;
 if(ad_obj[i]!=b || objc_probe_frame-ad_seen[i]>2)report("AD OBJECT frame=%d index=%d selector=%s obj=%08x pos=%.2f,%.2f size=%.2f,%.2f",objc_probe_frame,i,sel,(unsigned)b,(double)*(float*)(b+0x10),(double)*(float*)(b+0x14),(double)*(float*)(b+0x40),(double)*(float*)(b+0x44));
 ad_obj[i]=b;ad_inv[i]=inv;ad_seen[i]=objc_probe_frame;return 0;
}
static int ad_live(int i,unsigned frame){return ad_obj[i] && (int)frame-ad_seen[i]<=1;}
static int ad_call(int i,unsigned frame){
 if(!ad_live(i,frame))return 0;
 uintptr_t b=ad_obj[i],inv=ad_inv[i],cls=*(uint32_t*)b;
 if(cls!=mod.load_addr+0x6a3a00 && cls!=mod.load_addr+0x6c0ec0)return 0;
 if(*(uint32_t*)(b+0x1b8)!=inv || *(uint32_t*)inv!=mod.load_addr+0x61e960 || !(*(uint8_t*)(b+(cls==mod.load_addr+0x6a3a00?0x1c0:0x1bc))&1))return 0;
 if(((bo_get)(mod.load_addr+0x268ae4))((void*)inv,NULL)!=ad_map)return 0;
 uintptr_t sel=((bo_get)(mod.load_addr+0x268a34))((void*)inv,NULL);
 const char *name=elf_name(sel);
 if(strcmp(name,i==0?"restartPressed:":i==3?"toTitlePressed:":i==4?"startNextMissionPressed:":"toStorePressed:"))return 0;
 report("AD CALL frame=%u index=%d selector=%s",frame,i,name);
 /* Pass the actual sender, as Next disables its sender before transition. */
 typedef void (__attribute__((pcs("aapcs"))) *ad_action)(void*,void*,void*);
 uintptr_t fn=i==0?0x428480:i==3?0x428434:i==4?0x429504:0x427fd0;
 if(i==1||i==2){ad_shop=1;report("AD2 SHOP OPEN frame=%u",frame);}
 ((ad_action)(mod.load_addr+fn))((void*)ad_map,(void*)sel,(void*)b);return 1;
}
static void ce_observe(uintptr_t b){
 if(!b || az_direct || bp_paused)return;
 uintptr_t cls=*(uint32_t*)b;
 if(cls!=mod.load_addr+0x6a3a00 && cls!=mod.load_addr+0x6c0ec0)return;
 uintptr_t inv=*(uint32_t*)(b+0x1b8);
 if(!inv || *(uint32_t*)inv!=mod.load_addr+0x61e960)return;
 uintptr_t target=((bo_get)(mod.load_addr+0x268ae4))((void*)inv,NULL);
 if(!target || *(uint32_t*)target!=mod.load_addr+0x6c1bb0)return;
 const char *sel=elf_name(((bo_get)(mod.load_addr+0x268a34))((void*)inv,NULL));
 if(!strcmp(sel,"choosenMissionMap:") || !strcmp(sel,"closeMissionMapChooseMenu:"))cf_world=objc_probe_frame;
 if(!strcmp(sel,"closeMissionMapChooseMenu:")){
  float *xy=(float*)(b+0x10),*wh=(float*)(b+0x40);
  if(xy[0]>0 && xy[0]<40 && xy[1]>110 && xy[1]<160 && wh[1]>0 && wh[1]<40){cj3_world_x=(int)(xy[0]*4);cj3_world_y=(int)((160-xy[1])*3.4f);cj3_world_h=(int)(wh[1]*3.4f);}
 }
 if(!strcmp(sel,"choosenMissionMap:")){
  uintptr_t parent=*(uint32_t*)(b+0xd4);
  int trace=objc_probe_frame-ch2_chain_frame>=60;
  if(trace)ch2_chain_frame=objc_probe_frame;
  for(int depth=0;parent && depth<8;depth++){
   uintptr_t pc=*(uint32_t*)parent;
   if(!mapped(pc) || !mapped(pc+8))break;
   if(trace)report("CH2 CHAIN frame=%d depth=%d obj=%08x class=%08x name=%s",objc_probe_frame,depth,(unsigned)parent,(unsigned)(pc-mod.load_addr),elf_name(*(uint32_t*)(pc+8)));
   if(pc==mod.load_addr+0x69f580 || pc==mod.load_addr+0x6b7930){
    if(cg_world_menu!=parent || objc_probe_frame-cg_world_seen>2)report("CH2 WORLD FOUND frame=%d depth=%d class=%08x",objc_probe_frame,depth,(unsigned)(pc-mod.load_addr));
    cg_world_menu=parent;cg_world_seen=objc_probe_frame;ch2_world_class=pc;break;
   }
   uintptr_t next=*(uint32_t*)(parent+0xd4);if(next==parent)break;parent=next;
  }
 }
 if(!strcmp(sel,"choosedAMission:")){
  if(cj_scan!=objc_probe_frame){cj_scan=objc_probe_frame;cj_count=0;}
  int j=0;while(j<cj_count && cj_nodes[j]!=b)j++;
  if(j==cj_count && cj_count<256)cj_nodes[cj_count++]=b;
 }
 if(!strcmp(sel,"closeMissionSubChooseMenu:")){
  cf_levels=objc_probe_frame;cj_back=b;cj_back_inv=inv;cj_back_seen=objc_probe_frame;
  float *xy=(float*)(b+0x10),*wh=(float*)(b+0x40);
  if(xy[0]>0 && xy[0]<40 && xy[1]>110 && xy[1]<160 && wh[0]>0 && wh[0]<40 && wh[1]>0 && wh[1]<40){cj_back_x=(int)(xy[0]*4);cj_back_y=(int)((160-xy[1])*3.4f);cj_back_w=(int)(wh[0]*4);cj_back_h=(int)(wh[1]*3.4f);}
 }
 if(!strcmp(sel,"subMenuCanceled:"))cf_dialog=objc_probe_frame;
}
static int cf_current(unsigned frame){
 if((int)frame-cf_dialog<=1)return 3;
 if((int)frame-cf_levels<=1)return 2;
 if((int)frame-cf_world<=1)return 1;
 return 0;
}
static void bo_observe(uintptr_t receiver){
 if(!az_direct || bf_result || bk_enabled || !bk_map || !receiver)return;
 uintptr_t inv; if(!bo_match(receiver,&inv))return;
 if(bo_button!=receiver || bo_map!=bk_map || objc_probe_frame-bo_seen>2)report("BO READY frame=%d map=%08x button=%08x invocation=%08x",objc_probe_frame,(unsigned)bk_map,(unsigned)receiver,(unsigned)inv);
 bo_button=receiver;bo_inv=inv;bo_map=bk_map;bo_seen=objc_probe_frame;
}
static uintptr_t bp_button,bp_inv,bp_map;
static int bp_seen=-100;
static int bp_match(uintptr_t button,uintptr_t *out){
 if(!button || *(uint32_t*)button!=mod.load_addr+0x6a3a00 || !(*(uint8_t*)(button+0x1c0)&1))return 0;
 uintptr_t inv=*(uint32_t*)(button+0x1b8);
 if(!inv || *(uint32_t*)inv!=mod.load_addr+0x61e960)return 0;
 if(((bo_get)(mod.load_addr+0x268ae4))((void*)inv,NULL)!=bk_map)return 0;
 uintptr_t sel=((bo_get)(mod.load_addr+0x268a34))((void*)inv,NULL);
 if(strcmp(elf_name(sel),"resumePressed:"))return 0;
 *out=inv;return 1;
}
static void bp_observe(uintptr_t receiver){
 if(!bp_paused || !bk_map || bf_result || !receiver || *(uint32_t*)receiver!=mod.load_addr+0x6a3a00)return;
 uintptr_t inv=*(uint32_t*)(receiver+0x1b8);
 if(!inv || *(uint32_t*)inv!=mod.load_addr+0x61e960)return;
 uintptr_t target=((bo_get)(mod.load_addr+0x268ae4))((void*)inv,NULL);
 const char *sel=elf_name(((bo_get)(mod.load_addr+0x268a34))((void*)inv,NULL));
 if(objc_probe_frame%60==0)report("BS BUTTON frame=%d obj=%08x target=%08x selector=%s",objc_probe_frame,(unsigned)receiver,(unsigned)target,sel);
 if(target!=bk_map || !(*(uint8_t*)(receiver+0x1c0)&1))return;
 int j=!strcmp(sel,"restartPressed:")?0:!strcmp(sel,"resumePressed:")?1:-1;
 if(j<0)return;
 bs_button[j]=receiver;bs_inv[j]=inv;bs_seen[j]=objc_probe_frame;
}
static unsigned bh_desired,bh_applied;
static uintptr_t bh_player,bh_applied_player;
static int bh_seen=-100;
static const uint32_t bh_on[]={0x4849ec,0x484a00,0x484a24,0x484a3c};
static const uint32_t bh_off[]={0x4849d4,0x4849e0,0x484a14,0x484a48};
static const uint32_t bh_sel_on[]={0x5e0011,0x5e001e,0x5e002c,0x5e0039};
static const uint32_t bh_sel_off[]={0x5e0120,0x5e0140,0x5e0160,0x5e0180};
static void bh_apply(uintptr_t receiver){
 if(bh_applied_player!=receiver){bh_applied_player=receiver;bh_applied=0;}
 unsigned want=(bh_direct&&!bp_paused&&!bf_result&&az_direct&&bk_enabled&&!bk_neutral)?bh_desired:0;
 typedef void (__attribute__((pcs("aapcs"))) *action_fn)(void*,void*,void*);
 for(unsigned pass=0;pass<2;pass++)for(unsigned j=0;j<4;j++){
 unsigned bit=1u<<j;
 if(!((bh_applied^want)&bit) || (!!(want&bit)!=pass))continue;
 uint32_t off=pass?bh_on[j]:bh_off[j],sel=pass?bh_sel_on[j]:bh_sel_off[j];
 report("BN CALL frame=%d player=%08x action=%u down=%u fn=%08x sel=%08x",objc_probe_frame,(unsigned)receiver,j,pass,(unsigned)(mod.load_addr+off),(unsigned)(mod.load_addr+sel));
 ((action_fn)(mod.load_addr+off))((void*)receiver,(void*)(mod.load_addr+sel),NULL);
 report("BN RETURN frame=%d player=%08x action=%u down=%u",objc_probe_frame,(unsigned)receiver,j,pass);
 }
 bh_applied=want;
}
static void ak12_cancel(const char *reason);
extern void dispatch_probe_entry(void);
uintptr_t dispatch_probe_resume;
void dispatch_probe_log(uintptr_t receiver,uintptr_t selector,uintptr_t cls,uintptr_t caller){
 if(aj_menu_logged && !aj_diagnostic && (cls==mod.load_addr+0x6bcc20 || cls==mod.load_addr+0x6b8940)){
  if(ak6_counting){const char *n=elf_name(selector);
   if(cls==mod.load_addr+0x6bcc20 && !strcmp(n,"tick:"))ak6_poison++;
   if(cls==mod.load_addr+0x6b8940 && !strcmp(n,"initWithKey:andDelegate:andPosition:"))ak6_parts++;
  }return;
 }
 if(aj_menu_logged && !aj_diagnostic && cls!=mod.load_addr+0x6c1bb0 && cls!=mod.load_addr+0x6d8500 && cls!=mod.load_addr+0x6a69c0 && cls!=mod.load_addr+0x6b8900 && cls!=mod.load_addr+0x6d3490)return;
 const char *bl_sel=elf_name(selector);
 if(ak6_counting && cls==mod.load_addr+0x6b8900){
  if(!strcmp(bl_sel,"killedEnemyAt:"))ak6_deaths++;
  else if(!strcmp(bl_sel,"showExplosionEffectAt:radius:"))ak6_explosions++;
  else if(!strcmp(bl_sel,"showDeadEffectForEvent:atPoint:"))ak6_deadfx++;
  else if(!strcmp(bl_sel,"collectedCrystall:"))ak6_gems++;
 }
 if(!aj_menu_logged){
  static int aj2_second_seen,aj2_title_seen;
  if(!aj2_second_seen && !strcmp(bl_sel,"enterSecondSplash:")){aj2_second_seen=1;aj_stage("SECOND_SPLASH");}
  if(!aj2_title_seen && !strcmp(bl_sel,"enterTitle:")){aj2_title_seen=1;aj_stage("ENTER_TITLE");}
 }
 if(cls==mod.load_addr+0x6c1bb0){
  if(!strcmp(bl_sel,"showLevelChooseMenu")){ai_open=1;ai_title=receiver;report("AI OPEN frame=%d",objc_probe_frame);}
  for(int j=0;j<3;j++)if(!strcmp(bl_sel,ai_names[j])){ai_open=1;ai_title=receiver;ai_mode=j;ai_selected=0;memset(ai_items,0,sizeof ai_items);}
  if(!strcmp(bl_sel,"closeLevelChooseMenu:")||!strcmp(bl_sel,"lvlChooseMenuClosed:")||!strcmp(bl_sel,"performStart:")||!strcmp(bl_sel,"createMenu:")||!strcmp(bl_sel,"dealloc"))ai_reset();
 }

 if(cls==mod.load_addr+0x6c1bb0){
  if(!strcmp(bl_sel,"showAchievements")){af_reset();af_open=1;af_title=receiver;report("AF OPEN frame=%d",objc_probe_frame);}
  else if(!strcmp(bl_sel,"closeAchievements")||!strcmp(bl_sel,"createMenu:")||!strcmp(bl_sel,"dealloc"))af_reset();
 }
 if(cls==mod.load_addr+0x6d8500 && ae_live(objc_probe_frame) && receiver==ag_active() && !strcmp(bl_sel,"visit")){
  if(ag_scroll!=receiver || objc_probe_frame-ag_seen>2)report("AG LIST frame=%d tab=%d obj=%08x container=%08x size=%.2f,%.2f",objc_probe_frame,ae_tab,(unsigned)receiver,(unsigned)*(uint32_t*)(receiver+0xf0),(double)*(float*)(receiver+0x124),(double)*(float*)(receiver+0x128));
  ag_scroll=receiver;ag_seen=objc_probe_frame;
 }
 if(af_open && cls==mod.load_addr+0x6d8500){
  if(!strcmp(bl_sel,"setDirection:") && !af_scroll){af_scroll=receiver;report("AF LIST frame=%d obj=%08x",objc_probe_frame,(unsigned)receiver);}
  if(receiver==af_scroll && !strcmp(bl_sel,"visit"))af_seen=objc_probe_frame;
  if(receiver==af_scroll && !strcmp(bl_sel,"dealloc"))af_reset();
 }

 if(cls==mod.load_addr+0x6a69c0 && receiver==ae_forge){
  for(int j=0;j<4;j++)if(!strcmp(bl_sel,ae_names[j])){ae_tab=j;report("AE3 NATIVE TAB frame=%d tab=%d",objc_probe_frame,j);}
  if(coins_enabled() && !strcmp(bl_sel,"changeTabToIAP:")){ag52_left=1;ag5_open=1;ag5_focus=0;al4_amount[0]=10;al4_amount[1]=1;report("AG5 OPEN native button frame=%d",objc_probe_frame);}
  if(!strcmp(bl_sel,"showYesNoBox:andSelector:")){ak157_reset();ae_modal=1;report("AK157 OPEN frame=%d",objc_probe_frame);}
  if(ak157_kind(bl_sel)>=0){ae_modal=0;ak157_reset();}
  if(!strcmp(bl_sel,"onExit")||!strcmp(bl_sel,"dealloc"))ae_reset();
 }
 if(!strcmp(bl_sel,"closeForge:") && (cls==mod.load_addr+0x6c1bb0||cls==mod.load_addr+0x6b8900))ae_reset();
 if(cls==mod.load_addr+0x6c1bb0){
  if(!strcmp(bl_sel,"ccTouchBegan:withEvent:"))aa_intro_seen=objc_probe_frame;
  if(!strcmp(bl_sel,"createMenu:") || !strcmp(bl_sel,"removeIntroStuff"))aa_intro_done=1;
  if(aa_touch_mode && !strcmp(bl_sel,"prevPage:") && cj_page>0)cj_page--;
  if(aa_touch_mode && !strcmp(bl_sel,"nextPage:") && (cj_page+1)*20<cj_count)cj_page++;
  if(!strcmp(bl_sel,"commandOptions:") || !strcmp(bl_sel,"commandCredits:")){ck_screen=!strcmp(bl_sel,"commandCredits:")?1:2;ck_target=receiver;ck_focus=0;ck_open_frame=objc_probe_frame;gettimeofday(&ck_open_time,NULL);for(int i=0;i<4;i++){ck_obj[i]=0;ck_seen[i]=-100;}report("CK OPEN screen=%d",ck_screen);}
  else if((ck_screen==1 && !strcmp(bl_sel,"closeCredits")) || (ck_screen==2 && !strcmp(bl_sel,"closeOptions")))ck_screen=0;
 }
 if(ck_logs && ((cls==mod.load_addr+0x6c1bb0 && (strstr(bl_sel,"command") || strstr(bl_sel,"close") || strstr(bl_sel,"createMenu") || strstr(bl_sel,"choosed"))) || bt_touch_trace || ((bn_probe || bp_paused) && (strstr(bl_sel,"Touch") || strstr(bl_sel,"touch") || strstr(bl_sel,"Message") || strstr(bl_sel,"message") || strstr(bl_sel,"Mission") || strstr(bl_sel,"Controls") || strstr(bl_sel,"Delegate") || strstr(bl_sel,"resume") || strstr(bl_sel,"Resume") || strstr(bl_sel,"invoke") || strstr(bl_sel,"Pressed") || strstr(bl_sel,"Invocation") || strstr(bl_sel,"restart") || strstr(bl_sel,"loadMap") || strstr(bl_sel,"removeEverything"))))){
  static int bu_trace_frame=-1; static unsigned bu_trace_count;
  if(bu_trace_frame!=objc_probe_frame){bu_trace_frame=objc_probe_frame;bu_trace_count=0;}
  if(bu_trace_count++<80){
  const char *cn="?";
  if(!(cls&3)&&mapped(cls)&&mapped(cls+8))cn=elf_name(((uint32_t*)cls)[2]);
  report("BN TRACE frame=%d class=%s receiver=%08x selector=%s caller=%08x",objc_probe_frame,cn,(unsigned)receiver,bl_sel,(unsigned)(caller-mod.load_addr));
  }
 }

 if(caller>=mod.load_addr+0x425454 && caller<mod.load_addr+0x4254e8)
  report("BN registration frame=%d caller=%08x selector=%s receiver=%08x",objc_probe_frame,(unsigned)(caller-mod.load_addr),bl_sel,(unsigned)receiver);
 if(!strcmp(bl_sel,"addTargetedDelegate:priority:swallowsTouches:")||!strcmp(bl_sel,"removeDelegate:")||!strcmp(bl_sel,"makeMissionsTextDismissable"))
  report("BN delegate frame=%d caller=%08x selector=%s class=%08x",objc_probe_frame,(unsigned)caller,bl_sel,(unsigned)cls);
 if(cls==mod.load_addr+0x6b8900 && receiver){
  const char *bk_sel=elf_name(selector);
  if(!strcmp(bk_sel,"callMissionClearedWithImage:andText:")){ad_reset();ad_map=receiver;ad_success=1;ad_reward=1;}
  if(!strcmp(bk_sel,"makeMissionsTextDismissable") && ad_map==receiver && ad_reward==1){ad_reward=2;report("AD REWARD READY frame=%d",objc_probe_frame);}
  if(!strcmp(bk_sel,"ccTouchEnded:withEvent:") && ad_map==receiver && ad_reward==2){ad_reward=3;report("AD REWARD CONFIRM frame=%d",objc_probe_frame);}
  if(!strcmp(bk_sel,"callGameOver")){int success=ad_map==receiver && ad_success;ad_reset();ad_map=receiver;ad_success=success;}
  if(ad_map==receiver && !strcmp(bk_sel,"toStorePressed:")){ad_shop=1;report("AD2 SHOP OPEN frame=%d",objc_probe_frame);}
  if(ad_map==receiver && !strcmp(bk_sel,"closeForge:")){ad_shop=0;for(int i=0;i<5;i++)ad_seen[i]=-100;report("AD2 SHOP CLOSE frame=%d",objc_probe_frame);}
  if(ad_map==receiver && !strcmp(bk_sel,"restartPressed:") && ad_success)ad_next_pending=1;
  if(ad_map==receiver && !strcmp(bk_sel,"startNextMissionPressed:"))ad_next_pending=0;
  if(!strcmp(bk_sel,"removeEverything") || !strcmp(bk_sel,"dealloc") || !strcmp(bk_sel,"onExit"))ak12_cancel("map lifecycle");
  if(!strcmp(bk_sel,"removeEverything")){
   if(ad_map==receiver)ad_reset();
   if(bp_paused)report("AC PAUSE RESET frame=%d reason=map teardown",objc_probe_frame);
   bp_paused=0;bt_probe=0;bp_seen=-100;bp_button=0;bp_inv=0;bp_map=0;
   bs_focus=1;for(int j=0;j<3;j++){bs_seen[j]=-100;bs_button[j]=0;bs_inv[j]=0;}
   bh_desired=0;bk_neutral=1;
  }

  static int bl_frame=-1; static unsigned bl_count;
  if(bl_frame!=objc_probe_frame){bl_frame=objc_probe_frame;bl_count=0;}
  if(bl_count++<12 && (objc_probe_frame%120==0 || !strcmp(bk_sel,"nextMessage:") || !strcmp(bk_sel,"resumeControls:")))
   report("BN map frame=%d selector=%s controls=%u chat=%u",objc_probe_frame,bk_sel,(unsigned)*(uint8_t*)(receiver+0x200),(unsigned)*(uint32_t*)(receiver+0x208));
  if(bk_map!=receiver){ak12_cancel("map changed");bp_paused=0;bp_seen=-100;bp_button=0;bo_seen=-100;bo_button=0;bk_map=receiver;bk_ready=0;bk_request=0;bk_neutral=1;bk_enabled=0;}
  int enabled=(*(uint8_t*)(receiver+0x200)==1);
  if(enabled!=bk_enabled){bk_enabled=enabled;bk_neutral=1;bk_request=0;report("BN controls=%d frame=%d",enabled,objc_probe_frame);}
  
  
  
  uintptr_t player=*(uint32_t*)(receiver+0x108);
  if(player!=bh_player){bh_player=player;bh_applied_player=0;bh_applied=0;report("BN player=%08x frame=%d",(unsigned)player,objc_probe_frame);}
  bh_seen=objc_probe_frame;
  uintptr_t group=*(uint32_t*)(receiver+0x1c0);
  uintptr_t pause=*(uint32_t*)(receiver+0x214);
  static uintptr_t last_pause;
  if(pause!=last_pause){last_pause=pause;report("BC pauseGroup=%08x frame=%d",(unsigned)pause,objc_probe_frame);}
  if(group==pause)group=0;
  if(group && bf_result && group!=bf_result_group){bf_result=0;ad_reset();report("BF new control group frame=%d",objc_probe_frame);}
  if(group!=az_group){az_group=group;report("BC mainControlButtonGroup=%08x frame=%d",(unsigned)group,objc_probe_frame);}
  az_seen=objc_probe_frame;
 }
 if(receiver && cls==mod.load_addr+0x6b8900){
  if(selector==mod.load_addr+0x5dc548 || selector==mod.load_addr+0x5dc590 || selector==mod.load_addr+0x5dc560){
   ak12_cancel("result");bp_paused=0;bp_seen=-100;bf_result=1;bf_result_group=az_group;report("BF result event frame=%d selector=%s",objc_probe_frame,elf_name(selector));
  }
 }
 if(receiver && cls==mod.load_addr+0x6d3490 && receiver==bh_player && objc_probe_frame-bh_seen<=1 && !strcmp(elf_name(selector),"update:")){
  static uintptr_t last;
  if(last!=receiver){last=receiver;report("BN live Player update=%08x frame=%d",(unsigned)receiver,objc_probe_frame);}
  if(bh_direct||bh_applied)bh_apply(receiver);
 }
 /* Static Objective-C classes reside in the original ELF. Do not dereference unknown classes. */
 if(!(cls&3) && mapped(cls) && mapped(cls+16))return;
 report("DISPATCH INVALID frame=%d receiver=%08x selector=%08x name=%s isa=%08x caller=%08x",objc_probe_frame,(unsigned)receiver,(unsigned)selector,elf_name(selector),(unsigned)cls,(unsigned)caller);
}
extern void bq_resume_entry(void);
uintptr_t bq_resume_resume;
void bq_resume_event(uintptr_t receiver,unsigned event){report("BR ORIGINAL resumePressed frame=%d map=%08x",objc_probe_frame,(unsigned)receiver);if(receiver==bk_map){bp_paused=0;bk_neutral=1;bh_desired=0;}}
extern void bm_ready_entry(void),bm_next_entry(void),bm_resume_entry(void);
uintptr_t bm_ready_resume,bm_next_resume,bm_resume_resume;
static uintptr_t bm_ready_map;
void bm_event(uintptr_t receiver,unsigned event){
 report("BN ORIGINAL event=%u frame=%d map=%08x",event,objc_probe_frame,(unsigned)receiver);
 if(event!=1){bo_seen=-100;bo_button=0;}
 if(event==1){bm_ready_map=receiver;bk_ready=1;}
 else if(bm_ready_map==receiver){bm_ready_map=0;bk_ready=0;bk_request=0;}
}
static int bm_hook(uint32_t off,uint32_t expected,uintptr_t entry,uintptr_t *resume){
 uintptr_t pc=mod.load_addr+off,v=mod.patch_head;
 if(v<mod.patch_base || v-mod.patch_base>mod.patch_size || mod.patch_size-(v-mod.patch_base)<8 || (v&3))return 0;
 int64_t delta=(int64_t)v-(int64_t)(pc+8);
 if(*(uint32_t*)pc!=expected || delta< -33554432 || delta>33554428 || (delta&3))return 0;
 uint32_t veneer[]={0xe51ff004,(uint32_t)entry},branch=0xea000000|((uint32_t)(delta/4)&0xffffff);
 *resume=pc+4;memcpy((void*)v,veneer,8);memcpy((void*)pc,&branch,4);mod.patch_head+=8;
 kuKernelFlushCaches((void*)v,8);so_flush_caches(&mod);return 1;
}
/* AK7: typed AAPCS wrappers; original prologue replayed in ARM trampolines. */
typedef struct {float x,y;} ak7_point;
#define AK7_WRAP(ID,NAME,RET,ARGS,CALL) \
 extern RET __attribute__((pcs("aapcs"))) ak7_orig_##NAME ARGS; \
 uintptr_t ak7_resume_##NAME; \
 static RET __attribute__((pcs("aapcs"))) ak7_wrap_##NAME ARGS
static void ak7_record(unsigned id,uint64_t t){uint64_t d=sceKernelGetProcessTimeWide()-t;ak7_n[id]++;ak7_us[id]+=d;if(d>ak7_max[id])ak7_max[id]=d;}
#define AK7_VOID(ID,NAME,ARGS,CALL) AK7_WRAP(ID,NAME,void,ARGS,CALL){uint64_t t=ak7_active?sceKernelGetProcessTimeWide():0;ak7_orig_##NAME CALL;if(t)ak7_record(ID,t);}
AK7_VOID(0,death,(void *a,void *b,ak7_point p),(a,b,p))
/* AK12: bounded FIFO, only on the original render thread. No enemy pointers. */
typedef struct {void *map,*sel;ak7_point point;int radius;unsigned frame;uintptr_t player,group;} ak12_effect;
static ak12_effect ak12_queue[256];
static unsigned ak12_head,ak12_count,ak12_used,ak12_added,ak12_played,ak12_overflow,ak12_peak,ak12_wait;
static SceUID ak12_thread=-1;
static int ak12_rendering,ak12_draining;
static int ak121_enabled=1,ak121_trace;
static unsigned ak131_budget=2;
static FILE *ak121_progress;
static int ak121_flag(const char *path,int fallback){FILE *f=fopen(path,"r");if(!f)return fallback;int c=fgetc(f);fclose(f);return c=='0'?0:c=='1'?1:fallback;}
static void ak121_mark(const char *stage){
 if(!ck_logs || !ak121_progress)return;
 fprintf(ak121_progress,"frame=%d stage=%s pending=%u\n",objc_probe_frame,stage,ak12_count);fflush(ak121_progress);
}

static void ak12_cancel(const char *reason){
 if(ak12_count)report("AK12 CANCEL frame=%d pending=%u reason=%s",objc_probe_frame,ak12_count,reason);
 ak12_head=ak12_count=0;
}
AK7_WRAP(1,explosion,void,(void *a,void *b,ak7_point p,int r),(a,b,p,r)){
 int eligible=ak121_enabled && ak12_rendering && !aj_diagnostic && !ak12_draining && sceKernelGetThreadId()==ak12_thread && az_direct && bk_enabled && !bp_paused && !bf_result && (uintptr_t)a==bk_map && bh_player && az_group;
 if(eligible && (ak12_count || ak12_used>=ak131_budget)){
  if(ak12_count<256){unsigned tail=(ak12_head+ak12_count)%256;ak12_queue[tail]=(ak12_effect){a,b,p,r,(unsigned)objc_probe_frame,bh_player,az_group};ak12_count++;ak12_added++;if(ak12_count>ak12_peak)ak12_peak=ak12_count;return;}
  ak12_overflow++; /* Never silently discard an effect on overflow. */
 }
 if(eligible)ak12_used++;
 uint64_t t=ak7_active?sceKernelGetProcessTimeWide():0;ak7_orig_explosion(a,b,p,r);if(t)ak7_record(1,t);
}
static void ak12_drain(void){
 if(!ak121_enabled || !ak12_count || ak12_draining || sceKernelGetThreadId()!=ak12_thread)return;
 if(bp_paused)return;
 if(!az_direct || bf_result || !bk_map || !bk_enabled || objc_probe_frame-bh_seen>2 || objc_probe_frame-az_seen>2 || objc_probe_frame-be_visit_seen>2){ak12_cancel("inactive gameplay");return;}
 ak12_draining=1;
 while(ak12_count && ak12_used<ak131_budget){
  ak12_effect e=ak12_queue[ak12_head];
  if((uintptr_t)e.map!=bk_map || e.player!=bh_player || e.group!=az_group){ak12_cancel("scene identity");break;}
  if(e.frame==(unsigned)objc_probe_frame)break;
  ak12_head=(ak12_head+1)%256;ak12_count--;ak12_used++;ak12_played++;
  unsigned wait=(unsigned)objc_probe_frame-e.frame;if(wait>ak12_wait)ak12_wait=wait;
  ak121_mark("effect_begin");
  uint64_t t=ak7_active?sceKernelGetProcessTimeWide():0;ak7_orig_explosion(e.map,e.sel,e.point,e.radius);if(t)ak7_record(1,t);
  ak121_mark("effect_end");
  if(bp_paused || bf_result || !bk_enabled)break;
 }
 ak12_draining=0;
}
AK7_VOID(2,deadfx,(void *a,void *b,int e,ak7_point p),(a,b,e,p))
AK7_VOID(3,gem,(void *a,void *b,int e),(a,b,e))
AK7_WRAP(4,part,void*,(void *a,void *b,void *k,void *d,ak7_point p),(a,b,k,d,p)){uint64_t t=ak7_active?sceKernelGetProcessTimeWide():0;void *r=ak7_orig_part(a,b,k,d,p);if(t)ak7_record(4,t);return r;}
AK7_VOID(5,sync,(void *a,void *b,float dt),(a,b,dt))
AK7_VOID(6,poison,(void *a,void *b,float dt),(a,b,dt))
/* AK10: typed timing of original sprite/action/particle methods. */
#define AK10_RET(ID,NAME,ARGS,CALL) AK7_WRAP(ID,NAME,void*,ARGS,CALL){uint64_t t=ak7_active?sceKernelGetProcessTimeWide():0;void *r=ak7_orig_##NAME CALL;if(t)ak7_record(ID,t);return r;}
AK7_WRAP(7,spritefile,void*,(void *a,void *b,void *c),(a,b,c)){uint64_t mt=ak153_begin();uint64_t t=(!mt && ak7_active && !ak153_enabled)?sceKernelGetProcessTimeWide():0;void *r=ak7_orig_spritefile(a,b,c);if(t)ak7_record(7,t);ak153_end(7,mt);return r;}
AK7_WRAP(8,texture,void*,(void *a,void *b,void *c),(a,b,c)){uint64_t mt=ak153_begin();uint64_t t=(!mt && ak7_active && !ak153_enabled)?sceKernelGetProcessTimeWide():0;void *r=ak7_orig_texture(a,b,c);if(t)ak7_record(8,t);ak153_end(8,mt);return r;}
AK10_RET(9,runaction,(void *a,void *b,void *c),(a,b,c))
AK7_VOID(10,addaction,(void *a,void *b,void *c,void *d,signed char e),(a,b,c,d,e))
AK7_WRAP(11,actionupdate,void,(void *a,void *b,float dt),(a,b,dt)){uint64_t t=ak7_active?sceKernelGetProcessTimeWide():0;ak7_orig_actionupdate(a,b,dt);if(t)ak7_record(11,t);}
AK7_WRAP(12,addchild,void,(void *a,void *b,void *c,int z,int tag),(a,b,c,z,tag)){uint64_t mt=ak153_begin();uint64_t t=(!mt && ak7_active && !ak153_enabled)?sceKernelGetProcessTimeWide():0;ak7_orig_addchild(a,b,c,z,tag);if(t)ak7_record(12,t);ak153_end(12,mt);}
AK10_RET(13,quadinit,(void *a,void *b,unsigned n),(a,b,n))
AK7_VOID(14,particleupdate,(void *a,void *b,float dt),(a,b,dt))
AK7_VOID(15,quaddealloc,(void *a,void *b),(a,b))
AK10_RET(16,particlefile,(void *a,void *b,void *c),(a,b,c))
AK7_WRAP(17,spritetexture,void*,(void *a,void *b,void *c),(a,b,c)){uint64_t mt=ak153_begin();uint64_t t=(!mt && ak7_active && !ak153_enabled)?sceKernelGetProcessTimeWide():0;void *r=ak7_orig_spritetexture(a,b,c);if(t)ak7_record(17,t);ak153_end(17,mt);return r;}
#undef AK10_RET
AK7_VOID(18,removeaction,(void *a,void *b,void *c),(a,b,c))
AK7_VOID(19,removealltarget,(void *a,void *b,void *c),(a,b,c))
AK7_VOID(20,removeindex,(void *a,void *b,unsigned c,void *d),(a,b,c,d))
AK7_VOID(21,deletehash,(void *a,void *b,void *c),(a,b,c))
AK7_WRAP(22,removechild,void,(void *a,void *b,void *c,signed char d),(a,b,c,d)){uint64_t mt=ak153_begin();uint64_t t=(!mt && ak7_active && !ak153_enabled)?sceKernelGetProcessTimeWide():0;ak7_orig_removechild(a,b,c,d);if(t)ak7_record(22,t);ak153_end(22,mt);}
AK7_WRAP(23,detachchild,void,(void *a,void *b,void *c,signed char d),(a,b,c,d)){uint64_t mt=ak153_begin();uint64_t t=(!mt && ak7_active && !ak153_enabled)?sceKernelGetProcessTimeWide():0;ak7_orig_detachchild(a,b,c,d);if(t)ak7_record(23,t);ak153_end(23,mt);}
AK7_WRAP(24,cleanup,void,(void *a,void *b),(a,b)){uint64_t mt=ak153_begin();uint64_t t=(!mt && ak7_active && !ak153_enabled)?sceKernelGetProcessTimeWide():0;ak7_orig_cleanup(a,b);if(t)ak7_record(24,t);ak153_end(24,mt);}
AK7_WRAP(25,nodedealloc,void,(void *a,void *b),(a,b)){uint64_t mt=ak153_begin();uint64_t t=(!mt && ak7_active && !ak153_enabled)?sceKernelGetProcessTimeWide():0;ak7_orig_nodedealloc(a,b);if(t)ak7_record(25,t);ak153_end(25,mt);}
AK7_VOID(26,sequenceupdate,(void *a,void *b,float c),(a,b,c))
AK7_VOID(27,callfuncexecute,(void *a,void *b),(a,b))

AK7_WRAP(28,hatcell,void*,(void *a,void *b,void *c,void *d,void *e,void *f,int g,int h,int j),(a,b,c,d,e,f,g,h,j)){uint64_t t=ak153_begin();void *r=ak7_orig_hatcell(a,b,c,d,e,f,g,h,j);ak153_end(28,t);return r;}
AK7_WRAP(29,amuletcell,void*,(void *a,void *b,void *c,void *d,void *e,void *f,int g,int h,int j),(a,b,c,d,e,f,g,h,j)){uint64_t t=ak153_begin();void *r=ak7_orig_amuletcell(a,b,c,d,e,f,g,h,j);ak153_end(29,t);return r;}
AK7_WRAP(30,ringcell,void*,(void *a,void *b,void *c,void *d,void *e,void *f,int g,int h,int j),(a,b,c,d,e,f,g,h,j)){uint64_t t=ak153_begin();void *r=ak7_orig_ringcell(a,b,c,d,e,f,g,h,j);ak153_end(30,t);return r;}
AK7_WRAP(31,achievementrow,void*,(void *a,void *b,void *c,void *d),(a,b,c,d)){uint64_t t=ak153_begin();void *r=ak7_orig_achievementrow(a,b,c,d);ak153_end(31,t);return r;}
AK7_WRAP(32,achievements,void,(void *a,void *b),(a,b)){uint64_t t=ak153_begin();ak7_orig_achievements(a,b);ak153_end(32,t);}
AK7_WRAP(33,missions,void,(void *a,void *b,signed char c),(a,b,c)){uint64_t t=ak153_begin();ak7_orig_missions(a,b,c);ak153_end(33,t);}
AK7_WRAP(34,amulettab,void,(void *a,void *b,void *c),(a,b,c)){uint64_t t=ak153_begin();ak7_orig_amulettab(a,b,c);ak153_end(34,t);}
AK7_WRAP(35,ringtab,void,(void *a,void *b,void *c),(a,b,c)){uint64_t t=ak153_begin();ak7_orig_ringtab(a,b,c);ak153_end(35,t);}

/* AK13: reduce only the radius-derived visual loop; retain the tail and radius. */
static int ak131_install(void){
 int reduced=!aj_diagnostic && ak121_flag(ROOT "explosion-lite.cfg",1);
 uint32_t *site=(uint32_t*)(mod.load_addr+0x42bc48);
 if(*site!=0xe0804080 || site[1]!=0xe58d4010 || *(uint32_t*)(mod.load_addr+0x42c13c)!=0x1afffed4)return 0;
 ak131_budget=(!aj_diagnostic && ak121_flag(ROOT "explosion-three.cfg",0))?3:2;
 report("AK131 QUEUE budget=%u",ak131_budget);
 int half=reduced && ak121_flag(ROOT "explosion-half.cfg",1);
 /* ASR #1 halves the positive radius/10 loop count; existing zero-count branch retains tail. */
 if(reduced){*site=half?0xe1a040c0:0xe1a04000;so_flush_caches(&mod);}
 report("AK131 VISUAL mode=%s site=42bc48 word=%08x",half?"half":reduced?"ak13":"original",(unsigned)*site);
 report("AK13 VISUAL multiplier=%d site=42bc48",reduced?1:3);
 return 1;
}
static int ak7_install(void){
#define AK7_HOOK(NAME,OFF) bm_hook(OFF,0xe92d4ff0,(uintptr_t)ak7_wrap_##NAME,&ak7_resume_##NAME)
 int ok=AK7_HOOK(death,0x440004)&&AK7_HOOK(explosion,0x42bbc4)&&AK7_HOOK(deadfx,0x42c4bc)&&AK7_HOOK(gem,0x43fa0c)&&AK7_HOOK(part,0x447570)&&AK7_HOOK(sync,0x447a04)&&AK7_HOOK(poison,0x448db0);
 report("AK7 native timing hooks=%d",ok);
 if(!ok)return 0;
 if(!aj_diagnostic && !ak121_flag(ROOT "native-full-trace.cfg",0)){
  ok=AK7_HOOK(actionupdate,0x311984);
  report("AK13 native timing focused hooks=%d",ok);
  ak153_enabled=ak121_flag(ROOT "menu-native-trace.cfg",0);
  if(ok && ak153_enabled)ok=AK7_HOOK(spritefile,0x34a4fc)&&AK7_HOOK(texture,0x359fa0)&&AK7_HOOK(addchild,0x32f7c8)&&AK7_HOOK(spritetexture,0x34a328)&&bm_hook(0x32fec0,0xe92d4bf0,(uintptr_t)ak7_wrap_removechild,&ak7_resume_removechild)&&bm_hook(0x330304,0xe92d49f0,(uintptr_t)ak7_wrap_detachchild,&ak7_resume_detachchild)&&bm_hook(0x32f24c,0xe92d4870,(uintptr_t)ak7_wrap_cleanup,&ak7_resume_cleanup)&&AK7_HOOK(nodedealloc,0x32f388) && AK7_HOOK(hatcell,0x3e3c3c) && AK7_HOOK(amuletcell,0x3e8870) && AK7_HOOK(ringcell,0x3ec670) && AK7_HOOK(achievementrow,0x45b090) && AK7_HOOK(achievements,0x459e68) && AK7_HOOK(missions,0x462368) && AK7_HOOK(amulettab,0x3ea2ac) && AK7_HOOK(ringtab,0x3ee0ac);
  report("AK153 CONFIG enabled=%d hooks_ok=%d",ak153_enabled,ok);return ok;
 }
 ak153_enabled=0;
 ok=AK7_HOOK(spritefile,0x34a4fc)&&AK7_HOOK(texture,0x359fa0)&&AK7_HOOK(runaction,0x331100)&&AK7_HOOK(addaction,0x310210)&&AK7_HOOK(actionupdate,0x311984)&&AK7_HOOK(addchild,0x32f7c8)&&AK7_HOOK(quadinit,0x33e294)&&AK7_HOOK(particleupdate,0x33a48c)&&AK7_HOOK(quaddealloc,0x33e69c)&&AK7_HOOK(particlefile,0x337044)&&AK7_HOOK(spritetexture,0x34a328);
 report("AK10 native timing hooks=%d",ok);if(!ok)return 0;
 ok=1 && bm_hook(0x310ee4,0xe92d49f0,(uintptr_t)ak7_wrap_removeaction,&ak7_resume_removeaction) && bm_hook(0x310c48,0xe92d4ff0,(uintptr_t)ak7_wrap_removealltarget,&ak7_resume_removealltarget) && bm_hook(0x30fdfc,0xe92d4ff0,(uintptr_t)ak7_wrap_removeindex,&ak7_resume_removeindex) && bm_hook(0x30fa48,0xe92d4ff0,(uintptr_t)ak7_wrap_deletehash,&ak7_resume_deletehash) && bm_hook(0x32fec0,0xe92d4bf0,(uintptr_t)ak7_wrap_removechild,&ak7_resume_removechild) && bm_hook(0x330304,0xe92d49f0,(uintptr_t)ak7_wrap_detachchild,&ak7_resume_detachchild) && bm_hook(0x32f24c,0xe92d4870,(uintptr_t)ak7_wrap_cleanup,&ak7_resume_cleanup) && bm_hook(0x32f388,0xe92d4ff0,(uintptr_t)ak7_wrap_nodedealloc,&ak7_resume_nodedealloc) && bm_hook(0x308148,0xe92d4ff0,(uintptr_t)ak7_wrap_sequenceupdate,&ak7_resume_sequenceupdate) && bm_hook(0x3063c0,0xe92d4870,(uintptr_t)ak7_wrap_callfuncexecute,&ak7_resume_callfuncexecute);
 report("AK11 cleanup timing hooks=%d",ok);return ok;
}
#undef AK7_HOOK
#undef AK7_VOID
#undef AK7_WRAP
extern void ag62_damage_entry(void);
uintptr_t ag62_damage_resume;
int ag62_block_damage(uintptr_t player, int damage){
 if(!(cheat_enabled&1u) || !player || player!=bh_player || objc_probe_frame-bh_seen>1 || damage<=0 || bf_result) return 0;
 static int last=-1000;
 if(objc_probe_frame-last>=60){last=objc_probe_frame;report("AG62 BLOCK frame=%d player=%08x damage=%d",objc_probe_frame,(unsigned)player,damage);}
 return 1;
}
static int ag62_install(void){
 int ok=bm_hook(0x4882e8,0xe92d4ff0,(uintptr_t)ag62_damage_entry,&ag62_damage_resume);
 report("AG62 damage hook=%d",ok);return ok;
}
extern void ag63_timer_entry(void);
uintptr_t ag63_timer_resume, ag63_timer_skip;
int ag63_freeze_timer(uintptr_t player, uint32_t bits){
 if(!(cheat_enabled&4u) || !player || player!=bh_player || objc_probe_frame-bh_seen>1 || bf_result) return 0;
 if(!bits || (bits&0x80000000u) || (bits&0x7f800000u)==0x7f800000u) return 0;
 static int last=-1000;
 if(objc_probe_frame-last>=60){last=objc_probe_frame;report("AG63 FREEZE frame=%d player=%08x timer_bits=%08x power=%d",objc_probe_frame,(unsigned)player,(unsigned)bits,*(int*)(player+0x228));}
 return 1;
}
static int ag63_install(void){
 ag63_timer_skip=mod.load_addr+0x48b9e4;
 int ok=bm_hook(0x48b978,0xe1a00005,(uintptr_t)ag63_timer_entry,&ag63_timer_resume);
 report("AG63 timer hook=%d",ok);return ok;
}
static int bm_install(void){
 return bm_hook(0x425454,0xe92d48f0,(uintptr_t)bm_ready_entry,&bm_ready_resume)
 && bm_hook(0x43d144,0xe92d4ff0,(uintptr_t)bm_next_entry,&bm_next_resume)
 && bm_hook(0x43d600,0xe92d48f0,(uintptr_t)bm_resume_entry,&bm_resume_resume)
 && bm_hook(0x41ef3c,0xe92d4ff0,(uintptr_t)bq_resume_entry,&bq_resume_resume);
}
static void bm_advance(void){
 if(!bk_request)return;bk_request=0;
 if(!bk_map || bo_map!=bk_map || bk_enabled || bf_result || !az_direct || objc_probe_frame-bh_seen>2 || objc_probe_frame-bo_seen>1){report("BO advance blocked frame=%d seen=%d",objc_probe_frame,bo_seen);return;}
 uintptr_t inv; if(!bo_match(bo_button,&inv)||inv!=bo_inv){report("BO advance invalid button");return;}
 uintptr_t button=bo_button;bo_seen=-100;bo_button=0;bk_ready=0;
 typedef void (__attribute__((pcs("aapcs"))) *invoke_fn)(void*,void*);
 report("BO advance CALL frame=%d map=%08x button=%08x",objc_probe_frame,(unsigned)bk_map,(unsigned)button);
 ((invoke_fn)(mod.load_addr+0x268b94))((void*)inv,NULL);
 report("BO advance RETURN frame=%d",objc_probe_frame);
}
static void bp_start(unsigned frame){
 if(bp_paused){
  if(!bk_map || bf_result || *(uint32_t*)bk_map!=mod.load_addr+0x6b8900 || !bq_resume_resume){report("BR resume blocked frame=%u",frame);return;}
  bh_desired=0;bk_neutral=1;
  report("BR resume CALL frame=%u map=%08x",frame,(unsigned)bk_map);
  ((void (__attribute__((pcs("aapcs"))) *)(void*,void*,void*))(mod.load_addr+0x41ef3c))((void*)bk_map,(void*)(mod.load_addr+0x5dd390),NULL);
  report("BR resume RETURN frame=%u paused=%d",frame,bp_paused);return;
 }
 if(!az_direct || !bk_enabled || bf_result || bp_paused || !bk_map || (int)frame-bh_seen>2){report("BP START blocked frame=%u",frame);return;}
 if(*(uint32_t*)bk_map!=mod.load_addr+0x6b8900 || *(uint32_t*)(mod.load_addr+0x41dddc)!=0xe92d4ff0)return;
 bh_desired=0;bk_neutral=1;bp_paused=1;bt_probe=0;bs_focus=1;for(int j=0;j<3;j++)bs_seen[j]=-100;
 if(bh_player && bh_applied_player==bh_player && *(uint32_t*)bh_player==mod.load_addr+0x6d3490)bh_apply(bh_player);
 report("BP pause CALL frame=%u map=%08x",frame,(unsigned)bk_map);
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*,void*))(mod.load_addr+0x41dddc))((void*)bk_map,(void*)(mod.load_addr+0x5dcda0),NULL);
 report("BP pause RETURN frame=%u",frame);
}
static int dispatch_install(void){
 uintptr_t pc=mod.load_addr+0x2277d4,v=mod.patch_head;
 if(v<mod.patch_base || v-mod.patch_base>mod.patch_size || mod.patch_size-(v-mod.patch_base)<8 || (v&3))return 0;
 int64_t d=(int64_t)v-(int64_t)(pc+8);
 if(*(uint32_t*)pc!=0xe5960010 || d< -33554432 || d>33554428 || (d&3))return 0;
 uint32_t veneer[]={0xe51ff004,(uint32_t)(uintptr_t)dispatch_probe_entry},branch=0xea000000|((uint32_t)(d/4)&0xffffff);
 dispatch_probe_resume=pc+4;memcpy((void*)v,veneer,8);memcpy((void*)pc,&branch,4);mod.patch_head+=8;
 kuKernelFlushCaches((void*)v,8);so_flush_caches(&mod);report("DISPATCH invalid-class probe installed");return 1;
}

extern void format_probe_entry(void), object_string_probe_entry(void);
uintptr_t format_probe_resume, object_string_probe_resume;
static unsigned format_count;
void format_probe_log(uintptr_t fmt,uintptr_t args,uintptr_t caller,uintptr_t dest){
 report("FORMAT n=%u frame=%d caller=%08x dest=%08x args=%08x fmt=%08x text=%.160s",++format_count,objc_probe_frame,(unsigned)caller,(unsigned)dest,(unsigned)args,(unsigned)fmt,fmt?(const char*)fmt:"<null>");
}
uintptr_t object_string_probe_log(uintptr_t obj,uintptr_t caller){
 if(aj_diagnostic)report("OBKECT STRING frame=%d format_n=%u object=%08x caller=%08x static_text=%s",objc_probe_frame,format_count,(unsigned)obj,(unsigned)caller,elf_name(obj));
 if(obj==mod.load_addr+0x5a8fd0 && caller==mod.load_addr+0x5214a8 && mapped(obj+8) && !memcmp((void*)obj,"contents",9)){
  report("FORMAT compatibility: exact contents literal returned as C string");return obj;
 }
 return 0;
}
static int format_install(void){
 const uint32_t offsets[]={0x52249c,0x2c0c9c}, expected[]={0xeafff8ad,0xe92d4870};
 uintptr_t targets[]={(uintptr_t)format_probe_entry,(uintptr_t)object_string_probe_entry};
 uintptr_t v=mod.patch_head;
 if(v<mod.patch_base || v-mod.patch_base>mod.patch_size || mod.patch_size-(v-mod.patch_base)<16 || (v&3))return 0;
 for(unsigned i=0;i<2;i++){
  uintptr_t pc=mod.load_addr+offsets[i];int64_t d=(int64_t)(v+8*i)-(int64_t)(pc+8);
  if(*(uint32_t*)pc!=expected[i] || d< -33554432 || d>33554428 || (d&3))return 0;
 }
 format_probe_resume=mod.load_addr+0x520758;object_string_probe_resume=mod.load_addr+0x2c0ca0;
 for(unsigned i=0;i<2;i++){
  if(i==0 && !aj_diagnostic)continue;
  uintptr_t pc=mod.load_addr+offsets[i],at=v+8*i;int64_t d=(int64_t)at-(int64_t)(pc+8);
  uint32_t veneer[]={0xe51ff004,(uint32_t)targets[i]},branch=0xea000000|((uint32_t)(d/4)&0xffffff);
  memcpy((void*)at,veneer,8);memcpy((void*)pc,&branch,4);
 }
 mod.patch_head+=16;kuKernelFlushCaches((void*)v,16);so_flush_caches(&mod);report("FORMAT probes installed");return 1;
}

static void bs_restart(unsigned frame){
 if(!bp_paused || !bk_map || bf_result || *(uint32_t*)bk_map!=mod.load_addr+0x6b8900 || *(uint32_t*)(mod.load_addr+0x428480)!=0xe92d4ff0){report("BV restart blocked frame=%u",frame);return;}
 uintptr_t map=bk_map;
 ak12_cancel("restart command");
 report("BV restart CALL frame=%u map=%08x",frame,(unsigned)map);
 bp_paused=0;bh_desired=0;bk_neutral=1;bk_enabled=0;bk_request=0;bo_seen=-100;bo_button=0;
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*,void*))(mod.load_addr+0x428480))((void*)map,(void*)(mod.load_addr+0x5dd2a0),NULL);
 report("BV restart RETURN frame=%u",frame);
}
static void bx_title(unsigned frame){
 if(!bp_paused || !bk_map || bf_result || *(uint32_t*)bk_map!=mod.load_addr+0x6b8900 || *(uint32_t*)(mod.load_addr+0x428434)!=0xe92d4830){report("BX title blocked frame=%u",frame);return;}
 uintptr_t map=bk_map;
 ak12_cancel("title command");
 report("BX title CALL frame=%u map=%08x",frame,(unsigned)map);
 bp_paused=0;bt_probe=0;bh_desired=0;bk_neutral=1;bk_enabled=0;bk_request=0;bo_seen=-100;bo_button=0;
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*,void*))(mod.load_addr+0x428434))((void*)map,(void*)(mod.load_addr+0x5dd290),NULL);
 report("BX title RETURN frame=%u",frame);
}
/* Do not attach the two original top-button groups (tags 2713/2714).
   Their later getChildByTag: calls return nil, as supported by ObjC. */
static int cd2_install(void){
 const uint32_t sites[]={0x451470,0x451748};
 for(unsigned i=0;i<2;i++)if(*(uint32_t*)(mod.load_addr+sites[i])!=0xe12fff33)return 0;
 for(unsigned i=0;i<2;i++)*(uint32_t*)(mod.load_addr+sites[i])=0xe1a00000;
 so_flush_caches(&mod);
 report("CD2 top menu group attachment suppressed tags=2713,2714");return 1;
}
static int ad_social_install(void){
 const unsigned offsets[]={0x427ad0,0x427e84};
 for(int i=0;i<2;i++)if(*(uint32_t*)(mod.load_addr+offsets[i])!=0xe92d49f0)return 0;
 for(int i=0;i<2;i++)*(uint32_t*)(mod.load_addr+offsets[i])=0xe12fff1e;
 so_flush_caches(&mod);return 1;
}
#include "cheats.h"
#include "controls.h"

/* AK8: warm the original texture and per-map ResPack cache on the render thread. */
typedef void *(__attribute__((pcs("aapcs"))) *ak8_sel_fn)(const char *);
typedef void *(__attribute__((pcs("aapcs"))) *ak8_lookup_fn)(void *,void *);
typedef void *(__attribute__((pcs("aapcs"))) *ak8_msg0)(void *,void *);
typedef void *(__attribute__((pcs("aapcs"))) *ak8_msg1)(void *,void *,void *);
typedef void *(__attribute__((pcs("aapcs"))) *ak8_msg2)(void *,void *,void *,void *);
typedef void (__attribute__((pcs("aapcs"))) *ak8_void0)(void *,void *);
static void *ak8_sel(const char *n){return ((ak8_sel_fn)(mod.load_addr+0x228194))(n);}
static void *ak8_imp(void *o,void *sel){return o&&sel?((ak8_lookup_fn)(mod.load_addr+0x2277a4))(o,sel):NULL;}
static void *ak8_send0(void *o,const char *n){void *sel=ak8_sel(n),*imp=ak8_imp(o,sel);return imp?((ak8_msg0)imp)(o,sel):NULL;}
static void *ak8_send1(void *o,const char *n,void *arg){void *sel=ak8_sel(n),*imp=ak8_imp(o,sel);return imp?((ak8_msg1)imp)(o,sel,arg):NULL;}
static void ak8_warm(unsigned frame){
 static uintptr_t last_map; static int done;
 if(!aw_game || bf_result){last_map=0;done=0;return;}
 if(!bk_map || bp_paused || (int)frame-bh_seen>2 || *(uint32_t*)bk_map!=mod.load_addr+0x6b8900)return;
 if(last_map!=bk_map){last_map=bk_map;done=0;}
 if(done || aj_diagnostic)return;
 done=1;
 uint64_t t=sceKernelGetProcessTimeWide();
 void *pool=ak8_send0((void*)(mod.load_addr+0x610f90),"alloc");
 pool=ak8_send0(pool,"init");
 if(!pool){report("AK8 WARM frame=%u skipped=no_pool",frame);return;}
 void *cache=ak8_send0((void*)(mod.load_addr+0x6814e0),"sharedTextureCache");
 /* Original constant NSString for exploWeis.png, same cache key as the game. */
 void *tex=ak8_send1(cache,"addImage:",(void*)(mod.load_addr+0x6b8f40));
 uint64_t t2=sceKernelGetProcessTimeWide();
 /* Resolve NSString by its registered class name instead of assuming a class address. */
 void *ns=((void *(__attribute__((pcs("aapcs"))) *)(const char*))(mod.load_addr+0x2248cc))("NSString");
 void *key=ak8_send1(ns,"stringWithUTF8String:",(void*)"slime_0");
 void *sel=ak8_sel("getResPackFrame:key:");
 void *imp=ak8_imp((void*)bk_map,sel),*part=NULL;
 /* Only call the audited inherited implementation; never fabricate a game object. */
 if(key && (uintptr_t)imp==mod.load_addr+0x44aef0 && *(uint32_t*)(bk_map+0xec))
  part=((ak8_msg2)imp)((void*)bk_map,sel,(void*)(mod.load_addr+0x6b94ec),key);
 uint64_t t3=sceKernelGetProcessTimeWide();
 void *release=ak8_sel("release"),*rel=ak8_imp(pool,release);if(rel)((ak8_void0)rel)(pool,release);
 report("AK8 WARM frame=%u map=%08x texture=%d pack_frame=%d imp=%08x tex_us=%llu pack_us=%llu total_us=%llu",frame,(unsigned)bk_map,tex!=NULL,part!=NULL,(unsigned)(uintptr_t)imp,(unsigned long long)(t2-t),(unsigned long long)(t3-t2),(unsigned long long)(sceKernelGetProcessTimeWide()-t));
}

/* AK15: optional incremental native texture warmup, only on idle title frames. */
static int ak15_warm_enabled;
static void ak15_warm(unsigned frame,unsigned buttons){
 static unsigned next, idle;
 static const char *files[]={"sheet_lvlchoose.PNG","font_0.png","font8bold_0.png","sheet_a.PNG","font20_0.png","mLvlChooseBoxMissionsEndless.png","sheet_blacksmith.PNG","check_btn.png","MArrow.png","sheet_hats.PNG"};
 if(!ak15_warm_enabled || aj_diagnostic || next>=sizeof files/sizeof files[0])return;
 if(!aj_menu_logged || aw_game || bp_paused || cf_layer || ai_open || af_open || ck_screen || ae_live(frame) || aa_touch_mode || buttons || cc_menu_seen!=(int)frame){idle=0;return;}
 if(++idle<45)return;idle=0;
 uint64_t t=sceKernelGetProcessTimeWide();
 void *pool=ak8_send0((void*)(mod.load_addr+0x610f90),"alloc");
 pool=ak8_send0(pool,"init");if(!pool)return;
 void *ns=((void *(__attribute__((pcs("aapcs"))) *)(const char*))(mod.load_addr+0x2248cc))("NSString");
 void *key=ak8_send1(ns,"stringWithUTF8String:",(void*)files[next]);
 void *cache=ak8_send0((void*)(mod.load_addr+0x6814e0),"sharedTextureCache");
 void *tex=key?ak8_send1(cache,"addImage:",key):NULL;
 void *sel=ak8_sel("release"),*imp=ak8_imp(pool,sel);if(imp)((ak8_void0)imp)(pool,sel);
 report("AK15 WARM frame=%u file=%s ok=%d us=%llu",frame,files[next],tex!=NULL,(unsigned long long)(sceKernelGetProcessTimeWide()-t));next++;
}

/* AK154: warm only the original Hats texture on a confirmed idle title.
 * No retained cards, no deferred native purchases, no gameplay work. */
static int ak154_enabled;
static void ak154_warm(unsigned frame,const SceCtrlData *pad){
 static unsigned idle,done;
 if(!ak154_enabled || done || aj_diagnostic || ak15_warm_enabled)return;
 if(!aj_menu_logged || aw_game || bp_paused || cf_layer || ai_open || af_open || ck_screen || ae_live(frame) || aa_touch_mode || pad->buttons || pad->lx<104 || pad->lx>152 || pad->ly<104 || pad->ly>152 || cc_menu_seen!=(int)frame){idle=0;return;}
 if(++idle<120)return;
 done=1;
 uint64_t t=sceKernelGetProcessTimeWide();
 void *pool=ak8_send0((void*)(mod.load_addr+0x610f90),"alloc");
 if(pool)pool=ak8_send0(pool,"init");
 if(!pool){report("AK154 WARM skipped=no_pool");return;}
 void *ns=((void *(__attribute__((pcs("aapcs"))) *)(const char*))(mod.load_addr+0x2248cc))("NSString");
 void *key=ns?ak8_send1(ns,"stringWithUTF8String:",(void*)"sheet_hats.PNG"):NULL;
 void *cache=ak8_send0((void*)(mod.load_addr+0x6814e0),"sharedTextureCache");
 void *tex=key&&cache?ak8_send1(cache,"addImage:",key):NULL;
 int ok=tex!=NULL;
 void *sel=ak8_sel("release"),*imp=ak8_imp(pool,sel);if(imp)((ak8_void0)imp)(pool,sel);
 report("AK154 WARM frame=%u file=sheet_hats.PNG ok=%d us=%llu",frame,ok,(unsigned long long)(sceKernelGetProcessTimeWide()-t));
}

/* AK156: stagger only textures observed in the first Missions entry. */
static int ak156_enabled;
static void ak156_warm(unsigned frame,const SceCtrlData *pad){
 static unsigned idle,next;
 static const char *files[]={"sheet_lvlchoose.PNG","font_0.png","font8bold_0.png","sheet_a.PNG","font20_0.png"};
 if(!ak156_enabled || next>=sizeof files/sizeof files[0] || aj_diagnostic || ak15_warm_enabled)return;
 if(!aj_menu_logged || aw_game || bp_paused || cf_layer || ai_open || af_open || ck_screen || ae_live(frame) || aa_touch_mode || pad->buttons || pad->lx<104 || pad->lx>152 || pad->ly<104 || pad->ly>152 || cc_menu_seen!=(int)frame){idle=0;return;}
 if(++idle<180)return;
 idle=0;
 const char *file=files[next++];
 uint64_t t=sceKernelGetProcessTimeWide();
 void *pool=ak8_send0((void*)(mod.load_addr+0x610f90),"alloc");
 if(pool)pool=ak8_send0(pool,"init");
 if(!pool){report("AK156 WARM skipped=no_pool");return;}
 void *ns=((void *(__attribute__((pcs("aapcs"))) *)(const char*))(mod.load_addr+0x2248cc))("NSString");
 void *key=ns?ak8_send1(ns,"stringWithUTF8String:",(void*)file):NULL;
 void *cache=ak8_send0((void*)(mod.load_addr+0x6814e0),"sharedTextureCache");
 void *tex=key&&cache?ak8_send1(cache,"addImage:",key):NULL;
 int ok=tex!=NULL;
 void *sel=ak8_sel("release"),*imp=ak8_imp(pool,sel);if(imp)((ak8_void0)imp)(pool,sel);
 report("AK156 WARM frame=%u file=%s ok=%d us=%llu",frame,file,ok,(unsigned long long)(sceKernelGetProcessTimeWide()-t));
}

static int original_run(void){
 const char *names[]={"MsetAppVersionNumber","MsetCountryCode","MsetIsRetina","MsetMainActivity","Mrun","Mrender"};
 const uint32_t offsets[]={0x532130,0x533a5c,0x5334b4,0x532224,0x499de4,0x531bd0};
 uintptr_t fn[6];char name[128];void *env=&env_handle;
 for(unsigned i=0;i<6;i++){snprintf(name,sizeof name,"Java_com_miniclip_nativeJNI_CocoJNI_%s",names[i]);fn[i]=so_symbol(&mod,name);if(fn[i]!=mod.load_addr+offsets[i]){report("RUN symbol audit FAIL %s",names[i]);return 0;}}
 const void *tokens[]={app_version,country};
 for(unsigned i=0;i<2;i++){report("RUN BEGIN %s",names[i]);((void (__attribute__((pcs("aapcs"))) *)(void*,void*,const void*))fn[i])(env,NULL,tokens[i]);report("RUN END %s",names[i]);}
 report("RUN BEGIN MsetIsRetina value=0 (logical resolution experiment)");((void (__attribute__((pcs("aapcs"))) *)(void*,void*,int))fn[2])(env,NULL,0);report("RUN END MsetIsRetina");
 report("RUN BEGIN MsetMainActivity");((void (__attribute__((pcs("aapcs"))) *)(void*,void*,void*))fn[3])(env,NULL,&activity_token);report("RUN END MsetMainActivity");
 if(string_calls!=5)return 0;
 if(!format_install()){report("FORMAT install FAIL");return 0;}
 if(memcmp((void*)(mod.load_addr+0x5de0f0),"Pro Swipe Controls:",19)==0){memcpy((void*)(mod.load_addr+0x5de0f0),"Create Logs:       ",19);}
 if(*(uint32_t*)(mod.load_addr+0x4587cc)==0xe92d4ff0 && *(uint32_t*)(mod.load_addr+0x456874)==0xe92d4ff0){*(uint32_t*)(mod.load_addr+0x4587cc)=0xe12fff1e;*(uint32_t*)(mod.load_addr+0x456874)=0xe12fff1e;so_flush_caches(&mod);}else return 0;
 if(*(uint32_t*)(mod.load_addr+0x3f1fa4)!=0xe92d4ff0)return 0;
 *(uint32_t*)(mod.load_addr+0x3f1fa4)=0xe12fff1e;so_flush_caches(&mod);
 if(!ad_social_install()){report("AD social patch audit FAIL");return 0;}
 if(!cd2_install()){report("CD2 patch audit FAIL");return 0;}
 if(!az_install()){report("BB install FAIL");return 0;}
 if(!bm_install()){report("BN hook install FAIL");return 0;}
 if(!ag62_install() || !ag63_install() || !ak7_install() || !ak131_install())return 0;
 if(!dispatch_install()){report("DISPATCH install FAIL");return 0;}
 if(!sprite_install()){report("SPRITE install FAIL");return 0;}
 /* CCDirectorIOS setContentScaleFactor: force its original scalar argument to 1.0.
    Preserve the original setter, including size and projection updates. */
 uintptr_t scale_site=mod.load_addr+0x36eb6c;
 uint32_t scale_old=0xe1a04002, scale_new=0xe3a045fe;
 if(memcmp((void*)scale_site,&scale_old,4)!=0){report("SCALE patch audit FAIL");return 0;}
 memcpy((void*)scale_site,&scale_new,4);so_flush_caches(&mod);
 report("SCALE setter forced to 1.0; initial=%f",(double)*(float*)(mod.load_addr+0x68be20));
 if(!texture_compat_install()){report("TEXTURE compatibility install FAIL");return 0;}
 if(!image_end_install()){report("IMAGE return probe install FAIL");return 0;}
 if(!image_probe_install()){report("IMAGE probe install FAIL");return 0;}
 
 if(!objc_probe_install()){report("OBKC probe install FAIL");return 0;}
 if(!run_trace_install()){report("MRUN TRACE install FAIL");return 0;}
 /* AJ2: shorten only the second splash delay and fade, preserving callbacks. */
 if(!aj_diagnostic){
  uint32_t *delay=(uint32_t*)(mod.load_addr+0x3b6e4c);
  uint32_t *fade=(uint32_t*)(mod.load_addr+0x3b6f48);
  if(*delay==0xe3a02101 && *fade==0xe3a025ff){
   *delay=0xe3a025fe; /* mov r2, #0x3f800000 (1.0f) */
   *fade=0xe3a0243f; /* mov r2, #0x3f000000 (0.5f) */
   so_flush_caches(&mod);
   report("AJ2 SPLASH delay=1.0 fade=0.5");
  }else report("AJ2 SPLASH audit mismatch; original timing retained");
 }
 resource_trace=aj_diagnostic;
 glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
 report("ENV default GL_MODULATE before Mrun");
 if(!aj_diagnostic){
  uint64_t t=sceKernelGetProcessTimeWide();unsigned loaded=0;
  pthread_mutex_lock(&music_lock);
  for(unsigned n=1;n<=21;n++)if(n!=15 && effect_load(n))loaded++;
  unsigned bytes=effect_bytes;pthread_mutex_unlock(&music_lock);
  report("AK5 AUDIO WARM loaded=%u/20 bytes=%u us=%llu",loaded,bytes,(unsigned long long)(sceKernelGetProcessTimeWide()-t));
 }
 if(!aj_diagnostic){
  static const char *const assets[]={"sheet_parts.pac","sheet_parts.PNG","sheet_parts-hd.PNG"};
  unsigned char buf[4096];
  for(unsigned j=0;j<sizeof assets/sizeof assets[0];j++){
   char path[512];snprintf(path,sizeof path,ROOT "original-assets/%s",assets[j]);
   uint64_t t=sceKernelGetProcessTimeWide();FILE *f=fopen(path,"rb");size_t total=0;int ok=0;
   if(f){size_t n;while((n=fread(buf,1,sizeof buf,f))>0)total+=n;ok=!ferror(f);fclose(f);}
   report("AK6 ASSET WARM name=%s bytes=%u ok=%d us=%llu",assets[j],(unsigned)total,ok,(unsigned long long)(sceKernelGetProcessTimeWide()-t));
  }
 }
 aj_stage("MRUN_BEGIN");
 report("RUN BEGIN Mrun");
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*))fn[4])(env,NULL);
 aj_stage("MRUN_END");
 report("RUN END Mrun FPS calls=%u requested=%f",fps_calls,(double)requested_fps);
 if(!fps_calls)return 0;
 run_trace_remove();
 if(!au_init()) {music_shutdown();return 0;}
 report("BX SELECT returns to title in pause; START+SELECT diagnostic exit");
 uint64_t ak_sum=0,ak_max=0;unsigned ak_n=0,ak_slow=0; uint64_t ak2_sum_points=0,ak2_sum_batches=0;
 ak12_thread=sceKernelGetThreadId();
 ak152_enabled=ak121_flag(ROOT "asset-path-cache.cfg",1) && !aj_diagnostic;
 report("AK152 CONFIG path_cache=%d",ak152_enabled);
 ak15_warm_enabled=ak121_flag(ROOT "menu-warm.cfg",0);
 report("AK15 CONFIG warm=%d",ak15_warm_enabled);
 ak154_enabled=ak121_flag(ROOT "shop-warm.cfg",1);
 ak156_enabled=ak121_flag(ROOT "missions-warm.cfg",1);
 report("AK156 CONFIG missions_warm=%d",ak156_enabled);
 report("AK154 CONFIG shop_warm=%d native_trace=%d",ak154_enabled,ak153_enabled);
 ak121_enabled=ak121_flag(ROOT "explosion-queue.cfg",1);
 ak121_trace=ak121_flag(ROOT "queue-trace.cfg",0);
 if(ak121_trace)ak121_progress=fopen(ROOT "ak121-progress.log","w");
 report("AK121 CONFIG queue=%d trace=%d",ak121_enabled,ak121_progress!=NULL);
 ak151_thread=sceKernelGetThreadId();
 for(unsigned i=0;;i++){
 ak151_reset(ck_logs && !aw_game);
 ak153_reset();
 ak12_used=ak12_added=ak12_played=ak12_overflow=ak12_wait=0;ak12_peak=ak12_count;
 uint64_t ak_start=ck_logs?sceKernelGetProcessTimeWide():0;
 uint64_t ak3_pre=0,ak3_render=0,ak3_overlay=0,ak3_swap=0,ak3_end=0;
 ak6_counting=!!ak_start;ak6_deaths=ak6_explosions=ak6_deadfx=ak6_gems=ak6_poison=ak6_parts=0;
 ak3_active=!!ak_start;ak3_draws=ak3_indexed=ak3_tri=ak3_points=ak3_other=0;ak3_vertices=0;ak4_draw_us=ak4_draw_max=0;
 ak_uploads=0;ak_upload_us=0;ak2_points=ak2_batches=ak2_audio=0;ak2_audio_us=0;
 objc_probe_frame=(int)i;
 ak121_mark("input_begin");
 SceCtrlData pad={0};if(sceCtrlPeekBufferPositive(0,&pad,1)>0){
 if((pad.buttons&(SCE_CTRL_START|SCE_CTRL_SELECT))==(SCE_CTRL_START|SCE_CTRL_SELECT)){aa_touch_end_all();aw_update(0);au_release();report("RUN render stopped by user frame=%u",i);music_shutdown();if(ak121_progress){fclose(ak121_progress);ak121_progress=NULL;}return 1;}
 unsigned start_edge=(pad.buttons&~au_previous)&SCE_CTRL_START;
 au_poll(&pad,i);
 if(start_edge && !aa_touch_mode && !cheat_open && !cheat_ime){au_release();bt_probe=0;bp_start(i);}
 bm_advance();
 }
 if(reset_requested){
   reset_requested=0;
   /* Exact native defaults store only. Never traverse or erase directories. */
   if((remove(ROOT "files/Contents/Resources/NSUserDefaults.plist.tmp")==0 || errno==ENOENT) &&
      (remove(ROOT "files/Contents/Resources/NSUserDefaults.plist")==0 || errno==ENOENT)){
     report("AL7 RESET completed");music_shutdown();if(ak121_progress){fclose(ak121_progress);ak121_progress=NULL;}return 1;
   }
   reset_modal=2;reset_choice=0;
 }
 ak121_mark("input_end");
 ag54_tick(i);
 ak8_warm(i);
 ak15_warm(i,pad.buttons);
 ak154_warm(i,&pad);
 ak156_warm(i,&pad);
 objc_probe_frame=(int)i;diag_draw=0;diag_clear_calls=0;diag_clear_mask=0;
 if(diag_force_clear){GLboolean scissor=glIsEnabled(GL_SCISSOR_TEST);if(scissor)glDisable(GL_SCISSOR_TEST);glClear(GL_COLOR_BUFFER_BIT);if(scissor)glEnable(GL_SCISSOR_TEST);}
 if(aj_diagnostic && (i<5 || i%60==0))report("RENDER BEGIN frame=%u",i);
 memset(ak7_us,0,sizeof ak7_us);memset(ak7_max,0,sizeof ak7_max);memset(ak7_n,0,sizeof ak7_n);
 ak7_active=!!ak_start;
 if((!aw_game && !bp_paused) || bf_result)ak12_cancel("outside gameplay");
 if(ak_start)ak3_pre=sceKernelGetProcessTimeWide();
 ak121_mark("queue_begin");
 ak12_drain();
 ak121_mark("render_begin");
 ak12_rendering=1;
 ((void (__attribute__((pcs("aapcs"))) *)(void*,void*))fn[5])(env,NULL);
 if(ak_start)ak3_render=sceKernelGetProcessTimeWide();
 ak12_rendering=0;
 ak121_mark("render_end");
 ak7_active=0;
 if(ck_logs && (ak12_added || ak12_played || ak12_overflow))report("AK12 QUEUE frame=%u added=%u played=%u pending=%u used=%u peak=%u overflow=%u wait_frames=%u",i,ak12_added,ak12_played,ak12_count,ak12_used,ak12_peak,ak12_overflow,ak12_wait);
 if(aj_diagnostic && (i<5 || i%60==0))report("RENDER END frame=%u draws=%u total=%u",i,diag_draw,diag_total);
 if(ck_logs && aj_diagnostic && (i<5 || i%60==0))report("RENDER GLerror=%x contentScale=%f",(unsigned)glGetError(),(double)*(float*)(mod.load_addr+0x68be20));
 if(aj_diagnostic && (i<5 || i%60==0))report("CLEAR AUDIT frame=%u game_calls=%u mask=%x forced=%d env_mode=%x env_calls=%u modulate=%d",i,diag_clear_calls,diag_clear_mask,diag_force_clear,(unsigned)diag_env_mode,diag_env_calls,diag_modulate);
 if(ck_logs && aj_diagnostic && i%120==0){music_audit();effect_audit();}
 au_draw();
 if(ak_start)ak3_overlay=sceKernelGetProcessTimeWide();
 ak121_mark("swap_begin");
 vglSwapBuffers(cheat_ime ? GL_TRUE : GL_FALSE);
 ak121_mark("swap_end");
 if(ak_start)ak3_swap=sceKernelGetProcessTimeWide();
 cheat_tick();
 if(ak_start)ak3_end=sceKernelGetProcessTimeWide();
 ak3_active=0;ak6_counting=0;
 if(ak151_active){ak151_active=0;if(ak_start && ak3_end-ak_start>25000){ak151_dump(i);ak153_dump(i);report("AK152 PATH frame=%u hits=%u fallback=%u entries=%u",i,ak152_hits,ak152_misses,ak152_count);}}
 if(ak_start && ck_logs){
  uint64_t us=ak3_end-ak_start;
  if(aw_game && !bp_paused){ak_sum+=us;ak_n++;ak2_sum_points+=ak2_points;ak2_sum_batches+=ak2_batches;if(us>ak_max)ak_max=us;if(us>25000)ak_slow++;
   if(us>33000 || ak7_n[0]>=3){static const char *names[]={"death","explosion","deadfx","gem","part","sync","poison","spritefile","texture","runaction","addaction","actionupdate","addchild","quadinit","particleupdate","quaddealloc","particlefile","spritetexture","removeaction","removealltarget","removeindex","deletehash","removechild","detachchild","cleanup","nodedealloc","sequenceupdate","callfuncexecute"};for(unsigned j=0;j<28;j++)if(ak7_n[j])report("AK7 NATIVE frame=%u name=%s n=%u us=%llu max=%llu",i,names[j],ak7_n[j],(unsigned long long)ak7_us[j],(unsigned long long)ak7_max[j]);}
   ak6_parts=ak7_n[4];ak6_poison=ak7_n[6];
   if(us>33000 || ak6_deaths>=3)report("AK6 EVENTS frame=%u deaths=%u explosions=%u deadfx=%u gems=%u poison_ticks=%u parts=%u",i,ak6_deaths,ak6_explosions,ak6_deadfx,ak6_gems,ak6_poison,ak6_parts);
   if(us>33000 || i%120==0)report("AK3 STAGES frame=%u us=%llu pre=%llu render=%llu overlay=%llu swap=%llu post=%llu draws=%u indexed=%u tri=%u point=%u other=%u elements=%llu draw_us=%llu draw_max=%llu",i,(unsigned long long)us,(unsigned long long)(ak3_pre-ak_start),(unsigned long long)(ak3_render-ak3_pre),(unsigned long long)(ak3_overlay-ak3_render),(unsigned long long)(ak3_swap-ak3_overlay),(unsigned long long)(ak3_end-ak3_swap),ak3_draws,ak3_indexed,ak3_tri,ak3_points,ak3_other,(unsigned long long)ak3_vertices,(unsigned long long)ak4_draw_us,(unsigned long long)ak4_draw_max);
   if(us>33000 || ak_uploads)report("AK2 FRAME frame=%u us=%llu uploads=%u upload_us=%llu points=%u batches=%u audio=%u audio_us=%llu",i,(unsigned long long)us,ak_uploads,(unsigned long long)ak_upload_us,ak2_points,ak2_batches,ak2_audio,(unsigned long long)ak2_audio_us);
   if(ak_n>=120){report("AK2 PERF n=%u mean_us=%llu max_us=%llu slow25=%u points=%llu batches=%llu",ak_n,(unsigned long long)(ak_sum/ak_n),(unsigned long long)ak_max,ak_slow,(unsigned long long)ak2_sum_points,(unsigned long long)ak2_sum_batches);ak_n=ak_slow=0;ak_sum=ak_max=0;ak2_sum_points=ak2_sum_batches=0;}
  }else{if(us>25000)report("AK15 MENU frame=%u us=%llu pre=%llu render=%llu overlay=%llu swap=%llu post=%llu uploads=%u upload_us=%llu",i,(unsigned long long)us,(unsigned long long)(ak3_pre-ak_start),(unsigned long long)(ak3_render-ak3_pre),(unsigned long long)(ak3_overlay-ak3_render),(unsigned long long)(ak3_swap-ak3_overlay),(unsigned long long)(ak3_end-ak3_swap),ak_uploads,(unsigned long long)ak_upload_us);ak_n=ak_slow=0;ak_sum=ak_max=0;ak2_sum_points=ak2_sum_batches=0;}
 }
 if(ck_logs && logfile && ak121_trace && i%120==0)fflush(logfile);
 if(ck_logs && logfile && i%600==0 && (!aw_game || bp_paused)){uint64_t t=sceKernelGetProcessTimeWide();fflush(logfile);uint64_t elapsed=sceKernelGetProcessTimeWide()-t;if(elapsed>2000)report("AK3 FLUSH frame=%u us=%llu",i,(unsigned long long)elapsed);}
 }

}

int main(void){
 aj_start=sceKernelGetProcessTimeWide();
 SceCtrlData bootpad={0};
 if(sceCtrlPeekBufferPositive(0,&bootpad,1)>0)aj_diagnostic=!!(bootpad.buttons&SCE_CTRL_LTRIGGER);
 ck_load_logs(); cheat_load(); logfile=fopen(ROOT "build-al7.log","a");
 if(logfile && !aj_diagnostic)setvbuf(logfile,aj_log_buffer,_IOFBF,sizeof aj_log_buffer);
 report("SpellSword Build dev01l7 port 0.9.0 diagnostic=%d",aj_diagnostic);
 ak4_cpu_before=scePowerGetArmClockFrequency();
 int clock_rc=0;
 if(!aj_diagnostic && ak4_cpu_before>0 && ak4_cpu_before<444){clock_rc=scePowerSetArmClockFrequency(444);ak4_cpu_changed=clock_rc>=0;}
 report("AK4 CLOCK arm_before=%d arm_now=%d rc=%d bus=%d gpu=%d",ak4_cpu_before,scePowerGetArmClockFrequency(),clock_rc,scePowerGetBusClockFrequency(),scePowerGetGpuClockFrequency());
 SceUID mem=sceKernelAllocMemBlock("ss_frame",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,3*1024*1024,NULL);
 if(mem>=0 && sceKernelGetMemBlockBase(mem,(void**)&fb)>=0){color(aj_diagnostic?0xff20a0c9:0xff000000); SceDisplayFrameBuf frame={0};frame.size=sizeof frame;frame.base=fb;frame.pitch=960;frame.pixelformat=SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;frame.width=960;frame.height=544;sceDisplaySetFrameBuf(&frame,SCE_DISPLAY_SETBUF_NEXTFRAME);}
 int ok=test();aj_stage("LOADER");
 if(ok){ok=graphics_test();aj_stage("GRAPHICS");}
 if(ok){ok=original_init();aj_stage("CONSTRUCTORS");}
 if(ok){ok=original_jni();aj_stage("JNI");}
 if(ok){ok=original_config();aj_stage("CONFIG");}
 if(ok)ok=original_run();
 aj_booting=0;
 if(!graphics_ready)color(ok?0xff208020:0xff2020c0);
 report("RESULT=%s",ok?"PASS":"FAIL");
 if(ak4_cpu_changed)scePowerSetArmClockFrequency(ak4_cpu_before);
 if(logfile)fclose(logfile);
 sceKernelExitProcess(ok?0:1);return 0;
}
