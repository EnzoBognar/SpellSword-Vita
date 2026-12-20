static int reset_modal,reset_choice,reset_requested;
/* AG6: UI and persistent registration only; effects follow in AG61-63. */
static int cheat_open,cheat_ime,cheat_focus,cheat_msg,cheat_wait;
static unsigned cheat_unlocked;
static const char *cheat_codes[]={"InfiniteHealth","GetCoins","InfiniteCard"};
static const char *cheat_names[]={"INFINITE HEALTH","GET COINS","INFINITE CARD"};
static SceWChar16 cheat_input[33],cheat_initial[1],cheat_title[]={ 'C','h','e','a','t',' ','c','o','d','e',0 };
static void cheat_load(void){FILE *f=fopen(ROOT "cheats.cfg","r");unsigned u=0,e=0;if(f){if(fscanf(f,"%u %u",&u,&e)==2){cheat_unlocked=u&7;cheat_enabled=e&cheat_unlocked;}fclose(f);}}
static void cheat_save(void){FILE *f=fopen(ROOT "cheats.tmp","w");if(!f){cheat_msg=5;return;}int ok=fprintf(f,"%u %u\n",cheat_unlocked,cheat_enabled)>0; if(fclose(f))ok=0;if(!ok||rename(ROOT "cheats.tmp",ROOT "cheats.cfg"))cheat_msg=5;}
static void cheat_begin(void){cheat_open=1;reset_modal=0;reset_choice=0;cheat_focus=0;cheat_msg=0;report("AG61 OPEN");}
static int cheat_count(void){int n=0;for(int i=0;i<3;i++)if(cheat_unlocked&(1u<<i))n++;return n;}
static int cheat_index(int row){for(int i=0;i<3;i++)if((cheat_unlocked&(1u<<i))&&!--row)return i;return -1;}
static void cheat_activate(void){if(cheat_focus==cheat_count()+1){reset_modal=1;reset_choice=0;return;}if(cheat_focus){int i=cheat_index(cheat_focus);if(i>=0){cheat_enabled^=1u<<i;cheat_msg=0;cheat_save();report("AG61 TOGGLE index=%d enabled=%u",i,(cheat_enabled>>i)&1);}return;}
 SceImeDialogParam p; sceImeDialogParamInit(&p);memset(cheat_input,0,sizeof cheat_input);p.title=cheat_title;p.initialText=cheat_initial;p.inputTextBuffer=cheat_input;p.maxTextLength=32;p.type=SCE_IME_TYPE_BASIC_LATIN;p.supportedLanguages=0;p.languagesForced=0;
 int rc=sceImeDialogInit(&p);report("AG61 IME init=%x",rc);if(rc>=0)cheat_ime=1;else cheat_msg=4;
}
static void cheat_tick(void){if(!cheat_ime||sceImeDialogGetStatus()!=SCE_COMMON_DIALOG_STATUS_FINISHED)return;SceImeDialogResult res;memset(&res,0,sizeof res);int rc=sceImeDialogGetResult(&res);if(rc>=0&&res.button==SCE_IME_DIALOG_BUTTON_ENTER){char code[33];int j=0;for(;j<32&&cheat_input[j];j++)code[j]=cheat_input[j]<128?(char)cheat_input[j]:'?';code[j]=0;char *a=code;while(isspace((unsigned char)*a))a++;while(j>0&&isspace((unsigned char)code[j-1]))code[--j]=0;cheat_msg=1;for(int i=0;i<3;i++)if(!strcasecmp(a,cheat_codes[i])){unsigned bit=1u<<i;cheat_msg=(cheat_unlocked&bit)?3:2;cheat_unlocked|=bit;cheat_save();report("AG61 UNLOCK index=%d mask=%u",i,cheat_unlocked);break;}}sceImeDialogTerm();cheat_ime=0;cheat_wait=1;}
