/* Android ARM32 legacy pthread objects occupy one 32-bit word.
 * Keep native objects in a separate registry, never overwrite adjacent game memory.
 * Object destruction concurrent with use is outside POSIX's valid lifecycle.
 */
#include <pthread.h>
#include <sched.h>
static pthread_mutex_t registry_lock=PTHREAD_MUTEX_INITIALIZER;
static struct {void *key; int kind; void *native;} registry[1024];
static int obj(void *key,int kind,int explicit_init,const void *attr,void **out){
 if(!key)return EINVAL;
 if(attr)return ENOTSUP;
 int rc=pthread_mutex_lock(&registry_lock);if(rc)return rc;
 int empty=-1;
 for(int i=0;i<1024;i++){
  if(registry[i].key==key){if(registry[i].kind!=kind||explicit_init)rc=EBUSY;else *out=registry[i].native;goto done;}
  if(!registry[i].key&&empty<0)empty=i;
 }
 if(empty<0){rc=ENOMEM;goto done;}
 uint32_t initial=explicit_init?0:*(uint32_t*)key;
 if((kind==1 && initial!=0 && initial!=0x4000 && initial!=0x8000)||(kind==2&&initial!=0)){rc=EINVAL;goto done;}
 void *p=calloc(1,kind==1?sizeof(pthread_mutex_t):sizeof(pthread_cond_t));
 if(!p){rc=ENOMEM;goto done;}
 if(kind==1){pthread_mutexattr_t a;rc=pthread_mutexattr_init(&a);if(!rc){rc=pthread_mutexattr_settype(&a,initial==0x4000?PTHREAD_MUTEX_RECURSIVE:initial==0x8000?PTHREAD_MUTEX_ERRORCHECK:PTHREAD_MUTEX_NORMAL);if(!rc)rc=pthread_mutex_init(p,&a);pthread_mutexattr_destroy(&a);}}
 else rc=pthread_cond_init(p,NULL);
 if(rc){free(p);goto done;}
 registry[empty].key=key;registry[empty].kind=kind;registry[empty].native=p;*out=p;
 if(explicit_init)*(uint32_t*)key=0;
 done:pthread_mutex_unlock(&registry_lock);return rc;
}
static int destroy_obj(void *key,int kind){
 if(!key)return EINVAL;int rc=pthread_mutex_lock(&registry_lock);if(rc)return rc;rc=EINVAL;
 for(int i=0;i<1024;i++)if(registry[i].key==key&&registry[i].kind==kind){void *p=registry[i].native;rc=kind==1?pthread_mutex_destroy(p):pthread_cond_destroy(p);if(!rc){free(p);memset(&registry[i],0,sizeof registry[i]);*(uint32_t*)key=0;}break;}
 pthread_mutex_unlock(&registry_lock);return rc;
}
static int ss_mutex_init(void *m,const void *a){void *p;return obj(m,1,1,a,&p);}
static int ss_cond_init(void *m,const void *a){void *p;return obj(m,2,1,a,&p);}
static int ss_mutex_destroy(void *m){return destroy_obj(m,1);}
static int ss_cond_destroy(void *m){return destroy_obj(m,2);}
#define OBJ_CALL(name,kind,fn) static int name(void *m){void *p;int r=obj(m,kind,0,NULL,&p);return r?r:fn(p);}
OBJ_CALL(ss_mutex_lock,1,pthread_mutex_lock)
OBJ_CALL(ss_mutex_trylock,1,pthread_mutex_trylock)
OBJ_CALL(ss_mutex_unlock,1,pthread_mutex_unlock)
OBJ_CALL(ss_cond_signal,2,pthread_cond_signal)
OBJ_CALL(ss_cond_broadcast,2,pthread_cond_broadcast)
static int ss_cond_wait(void *c,void *m){void *p,*q;int r=obj(c,2,0,NULL,&p);if(!r)r=obj(m,1,0,NULL,&q);return r?r:pthread_cond_wait(p,q);}
static int ss_cond_timedwait(void *c,void *m,const int32_t *t){void *p,*q;if(!t)return EINVAL;struct timespec ts={.tv_sec=t[0],.tv_nsec=t[1]};int r=obj(c,2,0,NULL,&p);if(!r)r=obj(m,1,0,NULL,&q);return r?r:pthread_cond_timedwait(p,q,&ts);}
_Static_assert(sizeof(pthread_t)==4,"pthread_t ABI");
_Static_assert(sizeof(pthread_key_t)==4,"pthread_key_t ABI");
static int ss_thread_create(pthread_t *t,const void *attr,void *(*fn)(void*),void *arg){if(attr)return ENOTSUP;return pthread_create(t,NULL,fn,arg);}
