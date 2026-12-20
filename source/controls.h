/* Temporary pointer diagnostic, not the final navigation layer. */
typedef void (__attribute__((pcs("aapcs"))) *au_touch_fn)(void*,void*,int,float,float);
static au_touch_fn au_begin,au_end;
static int au_x=480,au_y=272,au_tx,au_ty,au_visible,au_held,au_armed;
static unsigned au_previous;
static int cc_axis, cj2_axis_y;
/* Experimental direct gameplay mode. Coordinates are AV observations, not final hitboxes. */
static int aw_game;
static unsigned aw_active;
static int aw_x[]={92,251,843,703};
static int aw_y[]={494,479,452,468};
static void aw_update(unsigned desired){
 for(unsigned j=0;j<4;j++)if((aw_active&(1u<<j))&&!(desired&(1u<<j))){
 report("AY END id=%u x=%d y=%d",j+1,aw_x[j],aw_y[j]);
 au_end(&env_handle,NULL,j+1,(float)aw_x[j],(float)aw_y[j]);aw_active&=~(1u<<j);}
 for(unsigned j=0;j<4;j++)if((desired&(1u<<j))&&!(aw_active&(1u<<j))){
 report("AY BEGIN id=%u x=%d y=%d",j+1,aw_x[j],aw_y[j]);
 au_begin(&env_handle,NULL,j+1,(float)aw_x[j],(float)aw_y[j]);aw_active|=1u<<j;}
}
static int au_init(void){
 uintptr_t b=so_symbol(&mod,"Java_com_miniclip_nativeJNI_CocoJNI_MtouchesBegin");
 uintptr_t e=so_symbol(&mod,"Java_com_miniclip_nativeJNI_CocoJNI_MtouchesEnd");
 if(b!=mod.load_addr+0x531d28 || e!=mod.load_addr+0x531d6c)return 0;
 au_begin=(au_touch_fn)b;au_end=(au_touch_fn)e;
 sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT,SCE_TOUCH_SAMPLING_STATE_START);
 int rc=sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
 report("AU input init begin=%08x end=%08x analog_rc=%d",(unsigned)b,(unsigned)e,rc);return 1;
}
static void au_release(void){if(!au_held)return;report("AU TOUCH END begin x=%d y=%d",au_tx,au_ty);bt_touch_trace=bt_probe;au_end(&env_handle,NULL,0,(float)au_tx,(float)au_ty);bt_touch_trace=0;au_held=0;report("AU TOUCH END returned");}
/* CF: 240x160 logical mission layout, scaled to Vita display.
 * Touch activation preserves native locks, paging and confirmation behavior. */
static void cf_xy(int focus,int *x,int *y,int *w,int *h){
 if(cf_layer==3){*x=focus?660:300;*y=374;*w=240;*h=68;return;}
 if(focus>=20){static const int xx[]={68,40,40},yy[]={58,238,425};
 int k=focus-20;if(!k){*x=cj_back_x;*y=cj_back_y;*w=cj_back_w;*h=cj_back_h;return;}*x=xx[k];*y=yy[k];*w=k?136:112;*h=k?116:95;return;}
 *x=224+156*(focus%5);*y=71+133*(focus/5);*w=136;*h=116;
}
static void cf_tap(int x,int y,unsigned frame){
 au_release();report("CH2 TAP frame=%u layer=%d focus=%d x=%d y=%d",frame,cf_layer,cf_focus,x,y);
 au_begin(&env_handle,NULL,0,(float)x,(float)y);
 au_tx=x;au_ty=y;au_held=1;
}
static int cf_poll(unsigned pressed,unsigned frame){
 cf_pointer=0;au_release();
 int layer=cf_current(frame);
 if(layer!=cf_layer){report("CH2 LAYER frame=%u %d->%d",frame,cf_layer,layer);if(layer==2 && cf_layer!=3)cj_page=0;cf_layer=layer;cf_focus=0;cf_pointer=0;au_release();au_visible=0;}
 if(!layer)return 0;
 if(pressed&SCE_CTRL_CIRCLE){if(layer==2 && cj_back_call(frame))return 1;cf_tap(layer==3?300:60,layer==3?374:55,frame);return 1;}


 if(layer==1){
  int dir=!!(pressed&SCE_CTRL_RIGHT)-!!(pressed&SCE_CTRL_LEFT);
  if(dir){
   uintptr_t menu=cg_world_menu;
   if(!menu || (int)frame-cg_world_seen>2){report("CH2 WORLD unavailable frame=%u dir=%d seen=%d",frame,dir,cg_world_seen);}
   else if(ch2_world_class==mod.load_addr+0x6b7930 && *(uint32_t*)menu==ch2_world_class && *(uint32_t*)(mod.load_addr+0x416af4)==0xe92d4830){
    int before=*(int*)(menu+0xec),next=before+dir;
    if(!(*(uint8_t*)(menu+0xeb)&1) || before<0 || before>3 || next<0 || next>3){report("CH2 WORLD blocked frame=%u index=%d next=%d enabled=%d",frame,before,next,*(uint8_t*)(menu+0xeb));}
    else{
     typedef void (__attribute__((pcs("aapcs"))) *ch2_set_index)(void*,void*,int);
     ((ch2_set_index)(mod.load_addr+0x416af4))((void*)menu,NULL,next);
     report("CH2 WORLD LineMenu frame=%u index=%d->%d",frame,before,*(int*)(menu+0xec));
    }
   }else if(ch2_world_class==mod.load_addr+0x69f580 && *(uint32_t*)menu==ch2_world_class){
    uintptr_t off=dir>0?0x3c7ef0:0x3c7d68;int before=*(int*)(menu+0xf4);
    if((*(uint8_t*)(menu+0x104)&1) && before>=0 && before<=3 && before+dir>=0 && before+dir<=3 && *(uint32_t*)(mod.load_addr+off)==0xe92d49f0){
     ((cb_action)(mod.load_addr+off))((void*)menu,NULL);report("CH2 WORLD CirculatingMenu frame=%u index=%d->%d",frame,before,*(int*)(menu+0xf4));
    }else report("CH2 WORLD blocked frame=%u index=%d dir=%d",frame,before,dir);
   }else report("CH2 WORLD invalid class frame=%u",frame);
  }else if(pressed&SCE_CTRL_CROSS){cf_tap(480,230,frame);}
  return 1;
 }
 if(layer==2){
  int n=cj_visible();static int last_n=-1,last_page=-1;
  if(n!=last_n || cj_page!=last_page){report("CJ GRID frame=%u total=%d page=%d visible=%d",frame,cj_count,cj_page,n);last_n=n;last_page=cj_page;}
  if(cf_focus<20 && cf_focus>=n)cf_focus=n? n-1:20;
 }
 if(layer==3){if(pressed&(SCE_CTRL_LEFT|SCE_CTRL_RIGHT))cf_focus=1-cf_focus;}
 else if(cf_focus>=20){
  if(pressed&SCE_CTRL_UP){if(cf_focus>20)cf_focus--;}
  if(pressed&SCE_CTRL_DOWN){if(cf_focus<22)cf_focus++;}
  if(pressed&SCE_CTRL_RIGHT){int n=cj_visible(),k=(cf_focus-20)*5;if(n)cf_focus=k<n?k:((n-1)/5)*5;}
 }else{
  if(pressed&SCE_CTRL_LEFT){if(cf_focus%5)cf_focus--;else cf_focus=20+(cf_focus/5>1?2:cf_focus/5);}
  else if((pressed&SCE_CTRL_RIGHT)&&cf_focus%5<4&&cf_focus+1<cj_visible())cf_focus++;
  else if((pressed&SCE_CTRL_UP)&&cf_focus>=5)cf_focus-=5;
  else if((pressed&SCE_CTRL_DOWN)&&cf_focus+5<cj_visible())cf_focus+=5;
 }
 if(pressed&(SCE_CTRL_UP|SCE_CTRL_DOWN|SCE_CTRL_LEFT|SCE_CTRL_RIGHT))report("CH2 FOCUS frame=%u layer=%d focus=%d",frame,layer,cf_focus);
 if(pressed&SCE_CTRL_CROSS){
 if(layer==2){if(cf_focus==20 && cj_back_call(frame))return 1;
 if(cf_focus==21){if(!cj_page)return 1;cj_page--;}
 if(cf_focus==22){if((cj_page+1)*20>=cj_count)return 1;cj_page++;}
 if(cf_focus<20 && cf_focus>=cj_visible())return 1;}
 int x,y,w,h;cf_xy(cf_focus,&x,&y,&w,&h);cf_tap(x,y,frame);}
 return 1;
}
/* Front touch uses separate IDs from synthetic controller contacts. */
static struct {int active,id,x,y,custom,missing;} aa_contacts[6];
static void aa_touch_end_all(void){for(int j=0;j<6;j++)if(aa_contacts[j].active){if(!aa_contacts[j].custom)au_end(&env_handle,NULL,16+j,(float)aa_contacts[j].x,(float)aa_contacts[j].y);aa_contacts[j].active=0;}}
static int ac_wait_lift;
static void aa_touch_poll(unsigned frame,int blocked){
 SceTouchData t={0}; if(sceTouchPeek(SCE_TOUCH_PORT_FRONT,&t,1)<=0)return;
 if(blocked){
  aa_touch_end_all();aa_touch_mode=0;
  if(t.reportNum && !ac_wait_lift)report("AC TOUCH BLOCK frame=%u",frame);
  ac_wait_lift=t.reportNum!=0;return;
 }
 if(ac_wait_lift){if(!t.reportNum)ac_wait_lift=0;return;}
 unsigned seen=0;
 for(unsigned k=0;k<t.reportNum && k<6;k++){
  int id=t.report[k].id,x=t.report[k].x/2,y=t.report[k].y/2;if(x>959)x=959;if(y>543)y=543;
  int j;for(j=0;j<6;j++)if(aa_contacts[j].active&&aa_contacts[j].id==id)break;
  if(j==6){for(j=0;j<6;j++)if(!aa_contacts[j].active)break;if(j==6)continue;
   if(!aa_touch_mode){aa_touch_mode=1;au_release();aw_update(0);bh_desired=0;au_visible=0;cf_pointer=0;bt_probe=0;report("AA INPUT touch frame=%u",frame);}
   aa_contacts[j].active=1;aa_contacts[j].id=id;aa_contacts[j].x=x;aa_contacts[j].y=y;aa_contacts[j].custom=0;aa_contacts[j].missing=0;
   if(cheat_open){aa_contacts[j].custom=1;if(!cheat_ime&&!cheat_wait){if(reset_modal){if(y>=300&&y<360&&x>=200&&x<440){reset_modal=0;}else if(reset_modal==1&&y>=300&&y<360&&x>=520&&x<760){reset_requested=1;}}else if(y>=410&&y<450&&x>=100&&x<=860){cheat_focus=cheat_count()+1;cheat_activate();}else if(y>=450){cheat_open=0;ck_focus=4;}else if(y>=90&&y<150){cheat_focus=0;cheat_activate();}else if(y>=160&&y<400){int row=1+(y-160)/80;if(row<=cheat_count()){cheat_focus=row;cheat_activate();}}}}
   else if(ck_screen==2 && x>=414&&x<=574&&y>=390&&y<=430){aa_contacts[j].custom=1;if(cheat_ready()){ck_focus=4;cheat_begin();}}
   else if(ag5_open && ae_live(frame)){aa_contacts[j].custom=1;if(x>=100&&x<=860&&y>=150&&y<400&&!(y>=270&&y<280)){ag5_focus=y>=280;if(x<240)al4_adjust(-1,1);else if(x>720)al4_adjust(1,1);}else if(y>=420&&y<480){if(x<480)ag5_grant(frame);else ag54_back(frame);}}
   else if(ci_active){aa_contacts[j].custom=1;}
   else if(ck_screen==2 && x>=260&&x<=727&&y>=267&&y<=383){aa_contacts[j].custom=1;if(y>=334)ck_toggle_logs();else if(ck_live(2,frame)){((cb_action)(mod.load_addr+0x268b94))((void*)ck_inv[2],NULL);ck_read_hints();}}
   else {bt_touch_trace=ck_logs;au_begin(&env_handle,NULL,16+j,(float)x,(float)y);bt_touch_trace=0;}
   report("AA TOUCH BEGIN frame=%u id=%d x=%d y=%d",frame,j,x,y);
  }else if(x!=aa_contacts[j].x||y!=aa_contacts[j].y){
   if(!aa_contacts[j].custom){typedef void (__attribute__((pcs("aapcs"))) *aa_move_fn)(int,int,int);bt_touch_trace=0;((aa_move_fn)(mod.load_addr+0x49b4e0))(16+j,x,y);bt_touch_trace=0;}
   aa_contacts[j].x=x;aa_contacts[j].y=y;
  }aa_contacts[j].missing=0;seen|=1u<<j;
 }
 for(int j=0;j<6;j++)if(aa_contacts[j].active&&!(seen&(1u<<j))&&++aa_contacts[j].missing>=2){if(!aa_contacts[j].custom){bt_touch_trace=ck_logs;au_end(&env_handle,NULL,16+j,(float)aa_contacts[j].x,(float)aa_contacts[j].y);bt_touch_trace=0;}aa_contacts[j].active=0;report("AA TOUCH END frame=%u id=%d",frame,j);}
 if(seen&&aa_touch_mode&&ck_screen==2){pthread_mutex_lock(&music_lock);for(int i=0;i<2;i++)if(ck_live(i,frame)&&*(uint32_t*)ck_obj[i]==mod.load_addr+0x69dc70){float v=*(float*)(ck_obj[i]+0x1c0);if(v>=0&&v<=1){if(i)effects_volume=v;else music_volume=v;}}pthread_mutex_unlock(&music_lock);}
}
static void au_poll(const SceCtrlData *p,unsigned frame){
 unsigned now=p->buttons, pressed=now&~au_previous,released=au_previous&~now;au_previous=now;
 if(cheat_ime)return;
 if(cheat_wait){if(!now){SceTouchData t;if(sceTouchPeek(SCE_TOUCH_PORT_FRONT,&t,1)>=0&&!t.reportNum)cheat_wait=0;}return;}
 /* A live title menu is an independent guard against stale pause state. */
 if(bp_paused && !aw_game && (ca_live(0,frame)||ca_live(1,frame))){
  bp_paused=0;bt_probe=0;au_visible=0;cf_pointer=0;au_release();bp_seen=-100;bp_button=0;bp_inv=0;bp_map=0;bs_focus=1;
  for(int j=0;j<3;j++){bs_seen[j]=-100;bs_button[j]=0;bs_inv[j]=0;}
  report("AC PAUSE RESET frame=%u reason=title menu",frame);
 }
 if(ad_map && !aw_game && (ca_live(0,frame)||ca_live(1,frame)))ad_reset();
 int ac_game=!bf_result && (aw_game || (az_group && (int)frame-az_seen<=2 && (int)frame-be_visit_seen<=2));
 aa_touch_poll(frame,ac_game&&!bp_paused);
 if(aa_touch_mode && (pressed || ((p->lx<78||p->lx>178||p->ly<78||p->ly>178)&&!cc_axis&&!cj2_axis_y))){aa_touch_end_all();aa_touch_mode=0;report("AA INPUT controller frame=%u",frame);}
 if(!au_armed){if(!(now&SCE_CTRL_CROSS))au_armed=1;return;}
 if(pressed||released)report("AU PAD frame=%u down=%08x up=%08x lx=%u ly=%u",frame,pressed,released,(unsigned)p->lx,(unsigned)p->ly);
 if(ci_active){
  au_visible=0;au_release();
  if(pressed&(SCE_CTRL_CROSS|SCE_CTRL_CIRCLE)){
   int id=ci_id,idx=ci_cancel;ci_active=0;
   uintptr_t cb=so_symbol(&mod,"Java_com_miniclip_nativeJNI_CocoJNI_MonMessageBoxButtonPressed");
   if(idx>=0 && cb==mod.load_addr+0x532254){
    ((void (__attribute__((pcs("aapcs"))) *)(void*,void*,int,int))cb)(&env_handle,NULL,id,idx);
    report("CI MESSAGE CLOSE id=%d callback=%d",id,idx);
   }else report("CI MESSAGE CLOSE id=%d no verified dismiss button; callback withheld",id);
  }return;
 }
 if(!aa_intro_done && (pressed&SCE_CTRL_CROSS)){cf_tap(480,272,frame);return;}
 if(!aa_intro_done)au_release();
 /* Require actual traversal of the known gameplay control group, not merely a live object. */
 
 int detected=!bf_result && az_group && (int)frame-be_visit_seen<=2 && (int)frame-az_seen<=2;
 if(detected!=aw_game){bn_probe=0;bk_request=0;bk_neutral=1;bh_desired=0;au_release();aw_update(0);aw_game=detected;az_direct=detected;az_hide=detected||bf_result;au_visible=0;report("BF auto mode=%d frame=%u group=%08x visit=%d seen=%d",detected,frame,(unsigned)az_group,be_visit_seen,az_seen);report("BN direct gameplay=%d frame=%u",detected,frame);}
 if(cheat_open){au_release();au_visible=0;if(reset_modal){if(pressed&SCE_CTRL_CIRCLE)reset_modal=0;else if(pressed&SCE_CTRL_LEFT)reset_choice=0;else if(pressed&SCE_CTRL_RIGHT)reset_choice=1;else if(pressed&SCE_CTRL_CROSS){if(reset_modal==1&&reset_choice)reset_requested=1;else reset_modal=0;}return;}if(pressed&SCE_CTRL_CIRCLE){cheat_open=0;ck_focus=4;}else if((pressed&SCE_CTRL_UP)&&cheat_focus>0)cheat_focus--;else if((pressed&SCE_CTRL_DOWN)&&cheat_focus<cheat_count()+1)cheat_focus++;else if(pressed&SCE_CTRL_CROSS)cheat_activate();return;}
 if(aa_touch_mode){bh_desired=0;int layer=cf_current(frame);if(layer!=cf_layer){if(layer==2&&cf_layer!=3)cj_page=0;cf_layer=layer;cf_focus=0;}return;}
 if(ai_open){au_release();au_visible=0;bh_desired=0;if(pressed&SCE_CTRL_CIRCLE){int found=0;for(int i=0;i<64;i++)if(ai_live(i,frame)&&ai_items[i].kind==3){found=ai_call(i,frame);break;}if(!found){report("AI4 BACK fallback frame=%u",frame);cf_tap(65,65,frame);}}else ai_poll(pressed,frame);return;}
 if(af_open){
  au_release();au_visible=0;bh_desired=0;
  if(pressed&SCE_CTRL_CIRCLE)af_close(frame);
  else {int dir=p->ly>178?1:p->ly<78?-1:0; if(dir)af_move(dir,frame);else af_axis=0;ah_scan((pressed&SCE_CTRL_DOWN)?1:(pressed&SCE_CTRL_UP)?-1:0,frame);}
  return;
 }
 if(ae_live(frame)){
  if(!coins_enabled()){ag52_left=ag5_open=0;}
  au_release();au_visible=0;bh_desired=0;
  if(pressed&(SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER|SCE_CTRL_CIRCLE))report("AE3 PAD frame=%u tab=%d modal=%d pressed=%08x",frame,ae_tab,ae_modal,pressed);
  if(ae_modal){
   if(pressed&SCE_CTRL_CIRCLE)ak157_call(0,frame);
   else if(pressed&SCE_CTRL_LEFT)ak157_focus=0;
   else if(pressed&SCE_CTRL_RIGHT)ak157_focus=1;
   else if(pressed&SCE_CTRL_CROSS)ak157_call(ak157_focus,frame);
   return;
  }
  if(!ae_modal){if(ag5_open){
   if(pressed&SCE_CTRL_CIRCLE){ag54_back(frame);}
   else if(pressed&SCE_CTRL_UP)ag5_focus=0;
   else if(pressed&SCE_CTRL_DOWN)ag5_focus=1;
   else if(pressed&SCE_CTRL_LEFT)al4_adjust(-1,1);
   else if(pressed&SCE_CTRL_RIGHT)al4_adjust(1,1);
   else if(pressed&SCE_CTRL_LTRIGGER)al4_adjust(-1,100);
   else if(pressed&SCE_CTRL_RTRIGGER)al4_adjust(1,100);
   else if(pressed&SCE_CTRL_CROSS)ag5_grant(frame);
  }else if(coins_enabled() && (pressed&SCE_CTRL_LEFT)){ag52_left=1;report("AG52 FOCUS frame=%u",frame);}
   else if(pressed&SCE_CTRL_RIGHT){ag52_left=0;}
   else if(ag52_left && (pressed&SCE_CTRL_CROSS)){ag5_open=1;ag5_focus=0;al4_amount[0]=10;al4_amount[1]=1;report("AG5 OPEN pad frame=%u",frame);}
   else if(pressed&SCE_CTRL_CIRCLE)ae_call(4,frame);
   else if(pressed&SCE_CTRL_LTRIGGER){ag52_left=0;ae_call(ae_tab==4?3:(ae_tab+3)%4,frame);}
   else if(pressed&SCE_CTRL_RTRIGGER){ag52_left=0;ae_call(ae_tab==4?0:(ae_tab+1)%4,frame);}
   else if(!ag52_left){int dir=p->ly>178?1:p->ly<78?-1:0;if(dir)ag_move(dir,frame);else ag_axis=0;ag2_scan((pressed&SCE_CTRL_DOWN)?1:(pressed&SCE_CTRL_UP)?-1:0,frame);if((pressed&SCE_CTRL_CROSS)&&!(pressed&(SCE_CTRL_UP|SCE_CTRL_DOWN))&&!dir)ag4_activate(frame);}}
  return;
 }
 if(ad_map && bf_result){
  au_release();au_visible=0;bh_desired=0;
  if(ad_shop)return;
  if(ad_reward){if(ad_reward==2 && (pressed&SCE_CTRL_CROSS)){report("AD REWARD X frame=%u",frame);cf_tap(480,300,frame);}return;}
  if(ad_live(4,frame)){if(pressed&SCE_CTRL_CROSS)ad_call(4,frame);return;}
  if(ad_next_pending)return;
  if(ad_live(0,frame)||ad_live(1,frame)||ad_live(2,frame)||ad_live(3,frame)){
   int ax=p->lx<78?-1:p->lx>178?1:0,ay=p->ly<78?-1:p->ly>178?1:0;
   if(ax && ax!=cc_axis)pressed|=ax<0?SCE_CTRL_LEFT:SCE_CTRL_RIGHT;
   if(ay && ay!=cj2_axis_y)pressed|=ay<0?SCE_CTRL_UP:SCE_CTRL_DOWN;
   cc_axis=ax;cj2_axis_y=ay;
   int f=ad_focus;
   if(pressed&SCE_CTRL_LEFT)f=f==3?0:2;
   if(pressed&SCE_CTRL_RIGHT)f=(f==1||f==2)?0:3;
   if(pressed&SCE_CTRL_UP)f=f==2?1:f==0?2:f;
   if(pressed&SCE_CTRL_DOWN)f=f==1?2:0;
   if(ad_live(f,frame))ad_focus=f;
   if(pressed&SCE_CTRL_CROSS){int success=ad_success,focus=ad_focus;if(ad_call(focus,frame)&&success&&focus==0&&ad_map)ad_next_pending=1;}
   return;
  }
 }
 if(bt_probe && !bp_paused && aw_game){au_release();bt_probe=0;au_visible=0;}
 

 if(bp_paused){bh_desired=0;bk_neutral=1;au_visible=0;if(pressed&SCE_CTRL_START)return;
 if(pressed&SCE_CTRL_UP){bs_focus=0;report("BV focus restart frame=%u",frame); }
 if(pressed&SCE_CTRL_RIGHT){bs_focus=1;report("BV focus continue frame=%u",frame); }
 if(pressed&SCE_CTRL_DOWN){bs_focus=2;report("BX focus title frame=%u",frame);}
 if(pressed&SCE_CTRL_SELECT)bx_title(frame);
 else if(pressed&SCE_CTRL_CIRCLE)bp_start(frame);
 else if((pressed&SCE_CTRL_TRIANGLE)||((pressed&SCE_CTRL_CROSS)&&bs_focus==0))bs_restart(frame);
 else if((pressed&SCE_CTRL_CROSS)&&bs_focus==1)bp_start(frame);
 else if((pressed&SCE_CTRL_CROSS)&&bs_focus==2)bx_title(frame);
 return;}
 if(aw_game && !bp_paused){unsigned desired=0;
 int ax=(int)p->lx-128;
 if((now&SCE_CTRL_LEFT)||ax< -40)desired|=1;
 if((now&SCE_CTRL_RIGHT)||ax>40)desired|=2;
 if((desired&3)==3)desired&=~3u;
 if(now&SCE_CTRL_CROSS)desired|=4;
 if(now&SCE_CTRL_SQUARE)desired|=8;
 if(!bk_enabled && (pressed&(SCE_CTRL_CROSS|SCE_CTRL_CIRCLE))){report("BO advance pad frame=%u pressed=%08x ready=%d",frame,pressed,bk_ready);bk_request=1;}
 if(!bk_enabled || bp_paused){desired=0;bk_neutral=1;}
 else if(bk_neutral){if(!desired)bk_neutral=0;desired=0;}
 if(bh_desired!=desired)report("BN desired frame=%u mask=%u",frame,desired);
 bh_desired=desired;
 if(desired && (int)frame-bh_seen>2 && frame%60==0)report("BN player stale frame=%u seen=%d",frame,bh_seen);
 return;}
 int cc_next=cc_axis;
 if(p->lx<78)cc_next=-1;else if(p->lx>178)cc_next=1;else if(p->lx>=104&&p->lx<=152)cc_next=0;
 unsigned cc_pressed=pressed;
 if(cc_next!=cc_axis && !(now&(SCE_CTRL_LEFT|SCE_CTRL_RIGHT|SCE_CTRL_UP|SCE_CTRL_DOWN)))cc_pressed|=cc_next<0?SCE_CTRL_LEFT:cc_next>0?SCE_CTRL_RIGHT:0;
 cc_axis=cc_next;
 /* Vertical stick edges use the same hysteresis as horizontal navigation. */
 int cj2_next_y=cj2_axis_y;
 if(p->ly<78)cj2_next_y=-1;else if(p->ly>178)cj2_next_y=1;else if(p->ly>=104&&p->ly<=152)cj2_next_y=0;
 if(!aw_game && !bp_paused && (cf_current(frame)==2 || ck_screen==2) && !cf_pointer && cj2_next_y!=cj2_axis_y && cj2_next_y && !(now&(SCE_CTRL_LEFT|SCE_CTRL_RIGHT|SCE_CTRL_UP|SCE_CTRL_DOWN)) && !(cc_pressed&(SCE_CTRL_LEFT|SCE_CTRL_RIGHT))){
  cc_pressed|=cj2_next_y<0?SCE_CTRL_UP:SCE_CTRL_DOWN;
  report("CJ2 ANALOG frame=%u ly=%u dir=%d",frame,(unsigned)p->ly,cj2_next_y);
 }
 cj2_axis_y=cj2_next_y;
 if(!aw_game && !bp_paused && ck_screen){
  au_release();au_visible=0;
  if(cc_pressed&SCE_CTRL_CIRCLE){ck_close();return;}
  if(ck_screen==2){
   if((cc_pressed&SCE_CTRL_UP)&&ck_focus>0)ck_focus--;
   if((cc_pressed&SCE_CTRL_DOWN)&&ck_focus<(cheat_ready()?4:3))ck_focus++;
   int dir=!!(cc_pressed&SCE_CTRL_RIGHT)-!!(cc_pressed&SCE_CTRL_LEFT);
   if(ck_focus<2 && dir)ck_adjust(ck_focus,dir,frame);
   if(cc_pressed&SCE_CTRL_CROSS){if(ck_focus==4 && cheat_ready())cheat_begin();else if(ck_focus==3)ck_toggle_logs();else if(ck_focus==2 && ck_live(2,frame)){((cb_action)(mod.load_addr+0x268b94))((void*)ck_inv[2],NULL);ck_read_hints();report("CK3 HINTS enabled=%d",ck_hints);}}
  }return;
 }
 if(!aw_game && !bp_paused && cf_poll(cc_pressed,frame)){au_visible=cf_pointer;return;}
 if(!aw_game && !bp_paused && !cf_layer && ca_poll(cc_pressed,frame)){au_release();au_visible=0;return;}
 au_visible=0;au_release();
}
/* Pixel overlays: no textures shipped, no filtering, preserve GL scissor/clear state. */
static int by_inside(int j,int x,int y){return x>=0&&y>=0&&x<by_w[j]&&y<by_w[j]&&by_mask[j][y][x];}
static int by_edge(int j,int x,int y){if(by_inside(j,x,y))return 0;return by_inside(j,x-1,y)||by_inside(j,x+1,y)||by_inside(j,x,y-1)||by_inside(j,x,y+1);}
static void by_rect(int x,int y,int w,int h){if(w>0&&h>0&&x>=0&&y>=0&&x+w<=960&&y+h<=544){glScissor(x,544-y-h,w,h);glClear(GL_COLOR_BUFFER_BIT);}}
#include "al_icons.h"
/* Draw compact reference sprites in one batch, preserving client-array state. */
static GLfloat al_vertices[1340*12],al_colors[1340*24];
static void al_icon(int id,int x,int y){
 const al_run *p=al_icons[id].p;unsigned n=al_icons[id].n;
 if(x<0)x=0;if(y<0)y=0;if(x+al_icons[id].w>960)x=960-al_icons[id].w;if(y+al_icons[id].h>544)y=544-al_icons[id].h;
 GLint matrix=GL_MODELVIEW,cs,ct,st;void *cp=NULL;
 glGetIntegerv(GL_MATRIX_MODE,&matrix);glGetIntegerv(GL_COLOR_ARRAY_SIZE,&cs);glGetIntegerv(GL_COLOR_ARRAY_TYPE,&ct);glGetIntegerv(GL_COLOR_ARRAY_STRIDE,&st);glGetPointerv(GL_COLOR_ARRAY_POINTER,&cp);
 GLboolean tex=glIsEnabled(GL_TEXTURE_2D),blend=glIsEnabled(GL_BLEND),depth=glIsEnabled(GL_DEPTH_TEST),scissor=glIsEnabled(GL_SCISSOR_TEST),cull=glIsEnabled(GL_CULL_FACE),alpha=glIsEnabled(GL_ALPHA_TEST),va=glIsEnabled(GL_VERTEX_ARRAY),ta=glIsEnabled(GL_TEXTURE_COORD_ARRAY),ca=glIsEnabled(GL_COLOR_ARRAY);
 GLfloat color[4];glGetFloatv(GL_CURRENT_COLOR,color);
 glDisable(GL_TEXTURE_2D);glDisable(GL_BLEND);glDisable(GL_DEPTH_TEST);glDisable(GL_SCISSOR_TEST);glDisable(GL_CULL_FACE);glDisable(GL_ALPHA_TEST);glDisableClientState(GL_TEXTURE_COORD_ARRAY);glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
 glMatrixMode(GL_PROJECTION);glPushMatrix();glLoadIdentity();glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
 for(unsigned i=0;i<n;i++){float l=(x+p[i].x)/480.f-1,t=1-(y+p[i].y)/272.f,r=l+p[i].n/480.f,b=t-1.f/272.f;float q[]={l,t,l,b,r,t,r,t,l,b,r,b};memcpy(al_vertices+i*12,q,sizeof q);for(int j=0;j<6;j++){float *c=al_colors+i*24+j*4;c[0]=p[i].r/255.f;c[1]=p[i].g/255.f;c[2]=p[i].b/255.f;c[3]=1;}}
 glVertexPointer(2,GL_FLOAT,0,al_vertices);glColorPointer(4,GL_FLOAT,0,al_colors);glDrawArrays(GL_TRIANGLES,0,n*6);
 glPopMatrix();glMatrixMode(GL_PROJECTION);glPopMatrix();glMatrixMode(matrix);
 if(diag_vsize>=2&&diag_vsize<=4)glVertexPointer(diag_vsize,diag_vtype,diag_vstride,diag_vptr);if(cs>=3&&cs<=4)glColorPointer(cs,ct,st,cp);
 if(!va)glDisableClientState(GL_VERTEX_ARRAY);if(ta)glEnableClientState(GL_TEXTURE_COORD_ARRAY);if(!ca)glDisableClientState(GL_COLOR_ARRAY);
 if(tex)glEnable(GL_TEXTURE_2D);if(blend)glEnable(GL_BLEND);if(depth)glEnable(GL_DEPTH_TEST);if(scissor)glEnable(GL_SCISSOR_TEST);if(cull)glEnable(GL_CULL_FACE);if(alpha)glEnable(GL_ALPHA_TEST);glColor4f(color[0],color[1],color[2],color[3]);
}
static void by_label(int x,int y,const unsigned char *rows,int width){
 glClearColor(0.08f,0.12f,0.20f,1);by_rect(x-3,y-3,width*2+6,16);
 glClearColor(0.9f,0.96f,1,1);for(int r=0;r<5;r++)for(int c=0;c<width;c++)if(rows[r*width+c])by_rect(x+c*2,y+r*2,2,2);
}
/* Native node bounds in the original 480x320 design space. */
static int ak14_rect(uintptr_t obj,int seen,int *r){
 if(!obj || objc_probe_frame-seen>1 || objc_probe_frame<seen)return 0;
 uintptr_t cls=*(uint32_t*)obj;
 if(cls!=mod.load_addr+0x6a3a00 && cls!=mod.load_addr+0x6c0ec0)return 0;
 float b[4];if(!ag3_bounds(obj,*(float*)(obj+0x40),*(float*)(obj+0x44),b))return 0;
 int l=(int)(b[0]*2),t=(int)(544-b[3]*1.7f),w=(int)((b[2]-b[0])*2),h=(int)((b[3]-b[1])*1.7f);
 if(w<10||h<10||l<0||t<0||l+w>960||t+h>544)return 0;
 r[0]=l;r[1]=t;r[2]=w;r[3]=h;return 1;
}
static void by_pause_draw(void){
 static const int cx[]={102,246,102},cy[]={258,337,409};
 static const unsigned char tri[]={0,0,1,0,0,0,1,0,1,0,0,1,0,1,0,1,0,0,0,1,1,1,1,1,1};
 static const unsigned char start[]={1,1,1,0,1,1,1,0,0,1,0,0,1,1,0,0,1,1,1,1,0,0,0,0,1,0,0,1,0,1,0,1,0,1,0,0,1,0,1,1,1,0,0,1,0,0,1,1,1,0,1,1,0,0,0,1,0,0,0,1,0,0,1,0,0,1,0,1,0,1,0,1,0,0,1,0,1,1,1,0,0,1,0,0,1,0,1,0,1,0,1,0,0,1,0};
 static const unsigned char select[]={1,1,1,0,1,1,1,0,1,0,0,0,1,1,1,0,1,1,1,0,1,1,1,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,1,0,1,1,1,0,1,1,0,0,1,0,0,0,1,1,0,0,1,0,0,0,0,1,0,0,0,1,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,0,1,0};
 GLint box[4];glGetIntegerv(GL_SCISSOR_BOX,box);GLboolean enabled=glIsEnabled(GL_SCISSOR_TEST);glEnable(GL_SCISSOR_TEST);
 if(by_ready){int j=bs_focus,n=by_w[j],left=cx[j]-2*n,top=cy[j]-(n*16/10);
  int r[4];float sx=4,sy=3.2f;
  if(j==1 && ak14_rect(bs_button[j],bs_seen[j],r)){left=r[0];top=r[1];sx=(float)r[2]/n;sy=(float)r[3]/n;}
  /* AK141: Continue sprite alignment, including fallback bounds. */
  if(j==1){left-=6;top-=6;}
  glClearColor(1,0.9f,0,1);
  for(int y=-1;y<=n;y++){int x=-1;while(x<=n){if(!by_edge(j,x,y)){x++;continue;}int a=x++;while(x<=n&&by_edge(j,x,y))x++;int y0=top+(int)(y*sy),y1=top+(int)((y+1)*sy);int x0=left+(int)(a*sx),x1=left+(int)(x*sx);by_rect(x0,y0,x1-x0,y1-y0);}}
 }
 al_icon(2,164,254);al_icon(7,307,331);al_icon(6,170,414);
 glScissor(box[0],box[1],box[2],box[3]);if(!enabled)glDisable(GL_SCISSOR_TEST);glClearColor(au_clear[0],au_clear[1],au_clear[2],au_clear[3]);
}
static void cf_draw(void){
 GLint box[4];glGetIntegerv(GL_SCISSOR_BOX,box);GLboolean enabled=glIsEnabled(GL_SCISSOR_TEST);glEnable(GL_SCISSOR_TEST);
 if(cf_layer>=2){
 int x,y,w,h;cf_xy(cf_focus,&x,&y,&w,&h);
 int l=x-w/2,t=y-h/2,r=x+w/2,b=y+h/2;
 if(l<2)l=2;if(t<2)t=2;if(r>958)r=958;if(b>542)b=542;
 glClearColor(1,0.9f,0,1);by_rect(l,t,r-l,3);by_rect(l,b-3,r-l,3);by_rect(l,t,3,b-t);by_rect(r-3,t,3,b-t);
 }
 if(cf_layer==3){for(int i=0;i<2;i++){int x,y,w,h;cf_xy(i,&x,&y,&w,&h);al_icon(i?0:1,x-12,y+h/2+5);}}
 if(cf_layer==1 || cf_layer==2){static const unsigned char circle[]={0,1,1,1,0,1,0,0,0,1,1,0,0,0,1,1,0,0,0,1,0,1,1,1,0};al_icon(1,(cf_layer==1?cj3_world_x:cj_back_x)-12,cf_layer==1?cj3_world_y+cj3_world_h/2+5:cj_back_y+cj_back_h/2+5);}
 glScissor(box[0],box[1],box[2],box[3]);if(!enabled)glDisable(GL_SCISSOR_TEST);glClearColor(au_clear[0],au_clear[1],au_clear[2],au_clear[3]);
}
static void ci_bitmap(const unsigned char *a,int w,int h,int y,int scale){
 int x0=(960-w*scale)/2,stride=(w+7)/8;
 for(int r=0;r<h;r++)for(int c=0;c<w;c++)if(a[r*stride+c/8]&(1u<<(c%8)))by_rect(x0+c*scale,y+r*scale,scale,scale);
}
static void ci_draw(void){
 GLint box[4];glGetIntegerv(GL_SCISSOR_BOX,box);GLboolean enabled=glIsEnabled(GL_SCISSOR_TEST);glEnable(GL_SCISSOR_TEST);
 glClearColor(.85f,.73f,.42f,1);by_rect(154,150,652,244);
 glClearColor(.08f,.09f,.13f,1);by_rect(158,154,644,236);
 glClearColor(.95f,.88f,.72f,1);
static const unsigned char ci_text0[]={49,225,240,8,30,8,56,112,68,223,3,50,17,17,9,34,8,68,136,36,65,4,50,9,18,9,66,8,130,132,20,65,8,42,9,18,9,66,8,130,4,20,65,8,170,8,242,8,66,8,130,4,28,79,8,202,8,146,9,66,8,130,132,20,65,8,204,16,17,9,34,8,68,136,36,65,4,196,224,16,249,30,248,56,120,68,223,3};
ci_bitmap(ci_text0,84,8,190,4);
static const unsigned char ci_text1[]={28,28,38,223,55,249,136,76,72,136,72,64,60,130,15,34,34,38,68,48,33,136,76,140,200,72,96,68,130,0,33,65,38,68,48,33,136,76,148,72,73,160,68,130,0,1,65,42,68,80,33,136,84,146,36,73,144,36,130,0,1,65,42,196,83,33,136,84,30,229,73,240,124,130,7,33,65,42,68,80,33,136,84,34,37,74,16,69,130,0,34,34,50,68,144,33,136,100,34,35,74,16,69,130,0,30,28,50,196,151,33,112,100,33,18,202,15,61,190,15};
ci_bitmap(ci_text1,116,8,250,3);
static const unsigned char ci_text2[]={17,130,3,112,4,28,28,31,9,66,4,136,4,34,34,1,10,33,8,132,4,65,2,1,6,33,8,4,4,65,4,1,6,33,8,4,4,65,56,15,138,32,8,132,4,65,32,1,137,64,4,136,4,34,34,1,145,128,3,120,124,28,28,31,128,0,0,0,0,0,0,0};
ci_bitmap(ci_text2,61,9,340,3);
 glScissor(box[0],box[1],box[2],box[3]);if(!enabled)glDisable(GL_SCISSOR_TEST);glClearColor(au_clear[0],au_clear[1],au_clear[2],au_clear[3]);
}
static void ag5_text(int x,int y,const char *s);
static void ck_draw(void){
 GLint box[4];glGetIntegerv(GL_SCISSOR_BOX,box);GLboolean enabled=glIsEnabled(GL_SCISSOR_TEST);glEnable(GL_SCISSOR_TEST);
 static const unsigned char circle[]={0,1,1,1,0,1,0,0,0,1,1,0,0,0,1,1,0,0,0,1,0,1,1,1,0};
 if(!aa_touch_mode)al_icon(1,ck_screen==2?94:56,ck_screen==2?112:103);
 if(ck_screen==2){
  /* Screen-space bounds calibrated from CK Vita photo. */
  const int ys[]={132,216,272,332,390}, bs[]={168,252,324,384,430};
  int l=260,r=727,t=ys[ck_focus],b=bs[ck_focus];
  if(ck_focus==2 || ck_focus==3){l=625;r=680;}
  if(cheat_ready()){glClearColor(.20f,.31f,.43f,1);by_rect(414,390,160,40);}
  if(ck_focus==4){l=414;r=574;b=430;}
  if(!aa_touch_mode){glClearColor(1,.9f,0,1);by_rect(l,t,r-l,3);by_rect(l,b-3,r-l,3);by_rect(l,t,3,b-t);by_rect(r-3,t,3,b-t);}
  for(int k=0;k<2;k++){
   int y=k?335:275;int on=k?ck_logs:ck_hints;
   glClearColor(.65f,.83f,.86f,1);by_rect(628,y,49,46);
   if(on)glClearColor(.77f,.65f,.15f,1);else glClearColor(.09f,.16f,.21f,1);by_rect(631,y+3,43,40);
  }
 }
 glScissor(box[0],box[1],box[2],box[3]);if(!enabled)glDisable(GL_SCISSOR_TEST);glClearColor(au_clear[0],au_clear[1],au_clear[2],au_clear[3]);
}
/* Batch pixel glyphs into two triangle lists, no per-pixel framebuffer clears. */
static GLfloat ab_text_vertices[15*35*12];
static void aa_text(int x,int y,const unsigned char *bits,int n){
 GLint matrix=GL_MODELVIEW;glGetIntegerv(GL_MATRIX_MODE,&matrix);
 GLboolean tex=glIsEnabled(GL_TEXTURE_2D),blend=glIsEnabled(GL_BLEND),depth=glIsEnabled(GL_DEPTH_TEST),scissor=glIsEnabled(GL_SCISSOR_TEST),cull=glIsEnabled(GL_CULL_FACE),alpha=glIsEnabled(GL_ALPHA_TEST);
 GLboolean va=glIsEnabled(GL_VERTEX_ARRAY),ta=glIsEnabled(GL_TEXTURE_COORD_ARRAY),ca=glIsEnabled(GL_COLOR_ARRAY);
 GLfloat color[4]={1,1,1,1};glGetFloatv(GL_CURRENT_COLOR,color);
 glDisable(GL_TEXTURE_2D);glDisable(GL_BLEND);glDisable(GL_DEPTH_TEST);glDisable(GL_SCISSOR_TEST);glDisable(GL_CULL_FACE);glDisable(GL_ALPHA_TEST);
 glDisableClientState(GL_TEXTURE_COORD_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glEnableClientState(GL_VERTEX_ARRAY);
 glMatrixMode(GL_PROJECTION);glPushMatrix();glLoadIdentity();glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
 for(int pass=0;pass<2;pass++){
  unsigned k=0;for(int i=0;i<n;i++)for(int r=0;r<7;r++)for(int c=0;c<5;c++)if(bits[i*7+r]&(16>>c)){
   GLfloat l=(x+i*12+c*2+!pass)/480.f-1.f,t=1.f-(y+r*2+!pass)/272.f,rr=l+2.f/480.f,b=t-2.f/272.f;
   GLfloat q[]={l,t,l,b,rr,t,rr,t,l,b,rr,b};memcpy(ab_text_vertices+k,q,sizeof q);k+=12;
  }
  if(pass)glColor4f(.95f,.95f,.9f,1);else glColor4f(.1f,.13f,.18f,1);
  glVertexPointer(2,GL_FLOAT,0,ab_text_vertices);glDrawArrays(GL_TRIANGLES,0,k/2);
 }
 glPopMatrix();glMatrixMode(GL_PROJECTION);glPopMatrix();glMatrixMode(matrix);
 if(diag_vsize>=2 && diag_vsize<=4)glVertexPointer(diag_vsize,diag_vtype,diag_vstride,diag_vptr);
 if(!va)glDisableClientState(GL_VERTEX_ARRAY);if(ta)glEnableClientState(GL_TEXTURE_COORD_ARRAY);if(ca)glEnableClientState(GL_COLOR_ARRAY);
 if(tex)glEnable(GL_TEXTURE_2D);if(blend)glEnable(GL_BLEND);if(depth)glEnable(GL_DEPTH_TEST);if(scissor)glEnable(GL_SCISSOR_TEST);if(cull)glEnable(GL_CULL_FACE);if(alpha)glEnable(GL_ALPHA_TEST);
 glColor4f(color[0],color[1],color[2],color[3]);
}
static void ag5_text(int x,int y,const char *s){
 static const char chars[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789+ :";
 static const unsigned char font[]={14,17,17,31,17,17,17,30,17,17,30,17,17,30,14,17,16,16,16,17,14,30,17,17,17,17,17,30,31,16,16,30,16,16,31,0,0,0,0,0,0,0,14,17,16,23,17,17,14,0,0,0,0,0,0,0,14,4,4,4,4,4,14,0,0,0,0,0,0,0,17,18,20,24,20,18,17,16,16,16,16,16,16,31,17,27,21,21,17,17,17,17,25,21,19,17,17,17,14,17,17,17,17,17,14,30,17,17,30,16,16,16,0,0,0,0,0,0,0,30,17,17,30,20,18,17,15,16,16,14,1,1,30,31,4,4,4,4,4,4,17,17,17,17,17,17,14,0,0,0,0,0,0,0,0,0,0,0,0,0,0,17,17,10,4,10,17,17,0,0,0,0,0,0,0,0,0,0,0,0,0,0,14,17,19,21,25,17,14,4,12,4,4,4,4,14,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,4,31,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
 unsigned char bits[105];int n=0;while(*s&&n<15){const char *q=strchr(chars,*s++);if(q&&*q>='0'&&*q<='9'){static const unsigned char digits[10][7]={{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14}};memcpy(bits+n*7,digits[*q-'0'],7);}else if(q&&*q=='F'){const unsigned char f[]={31,16,16,30,16,16,16};memcpy(bits+n*7,f,7);}else if(q&&*q=='Y'){const unsigned char f[]={17,17,10,4,4,4,4};memcpy(bits+n*7,f,7);}else if(q&&*q=='H'){const unsigned char f[]={17,17,17,31,17,17,17};memcpy(bits+n*7,f,7);}else if(q&&*q=='B'){const unsigned char f[]={30,17,17,30,17,17,30};memcpy(bits+n*7,f,7);}else if(q&&*q=='W'){const unsigned char f[]={17,17,17,21,21,27,17};memcpy(bits+n*7,f,7);}else memcpy(bits+n*7,font+7*(q?q-chars:36),7);n++;}if(n)aa_text(x,y,bits,n);
}
static void cheat_draw(void){
 GLint old[4];glGetIntegerv(GL_SCISSOR_BOX,old);GLboolean en=glIsEnabled(GL_SCISSOR_TEST);glEnable(GL_SCISSOR_TEST);
 glClearColor(.12f,.19f,.28f,1);by_rect(0,0,960,544);
 for(int row=0;row<=cheat_count();row++){int y=row?160+(row-1)*80:90;glClearColor(.20f,.31f,.43f,1);by_rect(100,y,760,60);if(row==cheat_focus&&!aa_touch_mode){glClearColor(1,.9f,0,1);by_rect(100,y,760,3);by_rect(100,y+57,760,3);by_rect(100,y,3,60);by_rect(857,y,3,60);}}
 glClearColor(.20f,.31f,.43f,1);by_rect(100,410,760,40);
 if(cheat_focus==cheat_count()+1&&!aa_touch_mode){glClearColor(1,.9f,0,1);by_rect(100,410,760,3);by_rect(100,447,760,3);by_rect(100,410,3,40);by_rect(857,410,3,40);}
 if(reset_modal){glClearColor(.12f,.19f,.28f,1);by_rect(0,0,960,544);glClearColor(.20f,.31f,.43f,1);by_rect(150,120,660,260);by_rect(200,300,240,60);if(reset_modal==1)by_rect(520,300,240,60);int x=reset_modal==1&&reset_choice?520:200;glClearColor(1,.9f,0,1);by_rect(x,300,240,3);by_rect(x,357,240,3);by_rect(x,300,3,60);by_rect(x+237,300,3,60);}
 glScissor(old[0],old[1],old[2],old[3]);if(!en)glDisable(GL_SCISSOR_TEST);glClearColor(au_clear[0],au_clear[1],au_clear[2],au_clear[3]);
 if(reset_modal){ag5_text(360,145,"RESET DATA");if(reset_modal==1){ag5_text(350,185,"THIS WILL ERASE");ag5_text(350,210,"YOUR SAVE DATA");ag5_text(350,235,"GAME WILL CLOSE");ag5_text(260,320,"CANCEL");ag5_text(580,320,"ERASE SAVE");}else{ag5_text(350,210,"RESET FAILED");ag5_text(260,320,"BACK");}return;}
 ag5_text(400,422,"RESET DATA");
 ag5_text(420,40,"CHEATS");ag5_text(130,112,"ENTER CODE");for(int row=1;row<=cheat_count();row++){int i=cheat_index(row),y=182+(row-1)*80;ag5_text(130,y,cheat_names[i]);ag5_text(740,y,(cheat_enabled&(1u<<i))?"ON":"OFF");}
 const char *msg[]={"","INVALID CODE","CHEAT UNLOCKED","ALREADY OPEN","KEYBOARD ERROR","SAVE ERROR"};ag5_text(130,490,msg[cheat_msg]);if(!aa_touch_mode){al_icon(0,280,460);ag5_text(312,465,"SELECT");al_icon(1,410,460);ag5_text(442,465,"BACK");}
}
static void ag5_draw(void){
 GLint old[4];glGetIntegerv(GL_SCISSOR_BOX,old);GLboolean en=glIsEnabled(GL_SCISSOR_TEST);glEnable(GL_SCISSOR_TEST);
 glClearColor(.12f,.19f,.28f,1);by_rect(0,0,960,544);
 for(int i=0;i<2;i++){int y=150+130*i;glClearColor(.20f,.31f,.43f,1);by_rect(100,y,760,120);if(i==ag5_focus){glClearColor(1,.9f,0,1);by_rect(100,y,760,3);by_rect(100,y+117,760,3);by_rect(100,y,3,120);by_rect(857,y,3,120);}}
 glScissor(old[0],old[1],old[2],old[3]);if(!en)glDisable(GL_SCISSOR_TEST);glClearColor(au_clear[0],au_clear[1],au_clear[2],au_clear[3]);
 char amount[16];ag5_text(426,85,"GET COINS");
 for(int i=0;i<2;i++){int y=150+130*i;const char *name=i?"DRAGON COINS":"RUPEES";ag5_text(480-(int)strlen(name)*6,y+20,name);snprintf(amount,sizeof amount,"%d",al4_amount[i]);ag5_text(480-(int)strlen(amount)*6,y+64,amount);ag5_text(145,y+64,"LESS");ag5_text(750,y+64,"MORE");}
 if(!aa_touch_mode){al_icon(0,280,430);al_icon(1,550,430);ag5_text(312,435,"GET");ag5_text(582,435,"BACK");al_icon(4,300,486);{static const unsigned char minus[]={0,0,0,31,0,0,0};aa_text(340,490,minus,1);}ag5_text(352,490,"100");al_icon(5,490,486);ag5_text(530,490,"+100");}else{ag5_text(300,435,"GET");ag5_text(582,435,"BACK");}
}
static void au_draw(void){
 static const unsigned char version[]={4,12,4,4,4,4,14,0,0,0,0,0,12,12,14,17,19,21,25,17,14,0,0,0,0,0,12,12,14,17,19,21,25,17,14};
 if(!aa_intro_done && !aa_touch_mode){al_icon(0,930,7);return;}
 if(!ai_open&&!af_open&&!ae_live(objc_probe_frame)&&!ck_screen&&!aw_game&&!bp_paused&&!cf_current(objc_probe_frame) && (ca_live(0,objc_probe_frame)||ca_live(1,objc_probe_frame))){al_icon(8,12,517);aa_text(888,522,version,5);}

 if(ci_active){ci_draw();return;}
 if(!aw_game && ck_screen){if(cheat_open)cheat_draw();else{ck_draw();if(cheat_ready())ag5_text(458,403,"CHEATS");}return;}
 if(ag5_open && ae_live(objc_probe_frame)){ag5_draw();return;}
 if(aa_touch_mode)return;
 if(ai_open){
  static const unsigned char o[]={0,1,1,1,0,1,0,0,0,1,1,0,0,0,1,1,0,0,0,1,0,1,1,1,0},l[]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1,1,1,1,1},r[]={1,1,1,1,0,1,0,0,0,1,1,1,1,1,0,1,0,1,0,0,1,0,0,1,0},x[]={1,0,0,0,1,0,1,0,1,0,0,0,1,0,0,0,1,0,1,0,1,0,0,0,1},left[]={0,0,1,0,0,0,1,0,0,0,1,1,1,1,1,0,1,0,0,0,0,0,1,0,0},right[]={0,0,1,0,0,0,0,0,1,0,1,1,1,1,1,0,0,0,1,0,0,0,1,0,0};
  GLint old[4];glGetIntegerv(GL_SCISSOR_BOX,old);GLboolean en=glIsEnabled(GL_SCISSOR_TEST);glEnable(GL_SCISSOR_TEST);
  al_icon(1,53,108);al_icon(4,196,87);al_icon(5,732,87);by_label(180,272,left,5);by_label(770,272,right,5);al_icon(0,468,498);
  glScissor(old[0],old[1],old[2],old[3]);if(!en)glDisable(GL_SCISSOR_TEST);glClearColor(au_clear[0],au_clear[1],au_clear[2],au_clear[3]);
  return;
 }
 if(af_open){
  static const unsigned char o[]={14,17,17,17,17,17,14};
  if(af_live(objc_probe_frame)){al_icon(1,56,103);if(ah_valid){
   int l=(int)(ah_box[0]*2),r=(int)(ah_box[2]*2),t=(int)(544-ah_box[3]*1.7f),b=(int)(544-ah_box[1]*1.7f);
   int vl=(int)fmaxf(0,ah_view[0]*2),vr=(int)fminf(960,ah_view[2]*2),vt=(int)fmaxf(0,544-ah_view[3]*1.7f),vb=(int)fminf(544,544-ah_view[1]*1.7f);
   int edges[4][4]={{l,t,r,t+3},{l,b-3,r,b},{l,t,l+3,b},{r-3,t,r,b}};
   GLint old[4];glGetIntegerv(GL_SCISSOR_BOX,old);GLboolean enabled=glIsEnabled(GL_SCISSOR_TEST);glEnable(GL_SCISSOR_TEST);glClearColor(1,.9f,0,1);
   for(int j=0;j<4;j++){int x=edges[j][0]>vl?edges[j][0]:vl,y=edges[j][1]>vt?edges[j][1]:vt,x2=edges[j][2]<vr?edges[j][2]:vr,y2=edges[j][3]<vb?edges[j][3]:vb;by_rect(x,y,x2-x,y2-y);}
   glScissor(old[0],old[1],old[2],old[3]);if(!enabled)glDisable(GL_SCISSOR_TEST);glClearColor(au_clear[0],au_clear[1],au_clear[2],au_clear[3]);
}}
  return;
 }
 if(ae_live(objc_probe_frame)){
  static const unsigned char o[]={14,17,17,17,17,17,14};
  if(ae_modal){
   int r[4],i=ak157_focus;
   if(ak157_live(i,objc_probe_frame)&&ak14_rect(ak157_btn[i],ak157_seen[i],r)){
    GLint old[4];glGetIntegerv(GL_SCISSOR_BOX,old);GLboolean en=glIsEnabled(GL_SCISSOR_TEST);glEnable(GL_SCISSOR_TEST);glClearColor(1,.9f,0,1);
    by_rect(r[0],r[1],r[2],3);by_rect(r[0],r[1]+r[3]-3,r[2],3);by_rect(r[0],r[1],3,r[3]);by_rect(r[0]+r[2]-3,r[1],3,r[3]);
    glScissor(old[0],old[1],old[2],old[3]);if(!en)glDisable(GL_SCISSOR_TEST);glClearColor(au_clear[0],au_clear[1],au_clear[2],au_clear[3]);
   }
   for(int j=0;j<2;j++){int q[4];if(ak157_live(j,objc_probe_frame)&&ak14_rect(ak157_btn[j],ak157_seen[j],q))al_icon(j?0:1,q[0]+q[2]/2-12,q[1]+q[3]+5);}
   return;
  }
  if(!ae_modal && ag52_left && ag52_button && objc_probe_frame-ag52_seen<=1){
   float r[4]; af_point wh=((af_get)(mod.load_addr+0x332f44))((void*)ag52_button,NULL);
   if(ag3_bounds(ag52_button,wh.x,wh.y,r)){int x=(int)(r[0]*2),y=(int)(544-r[3]*1.7f),w=(int)((r[2]-r[0])*2),h=(int)((r[3]-r[1])*1.7f);GLint old[4];glGetIntegerv(GL_SCISSOR_BOX,old);GLboolean en=glIsEnabled(GL_SCISSOR_TEST);glEnable(GL_SCISSOR_TEST);glClearColor(1,.9f,0,1);by_rect(x,y,w,3);by_rect(x,y+h-3,w,3);by_rect(x,y,3,h);by_rect(x+w-3,y,3,h);glScissor(old[0],old[1],old[2],old[3]);if(!en)glDisable(GL_SCISSOR_TEST);glClearColor(au_clear[0],au_clear[1],au_clear[2],au_clear[3]);}}
  if(!ae_modal && !ag52_left && ag3_valid && ag2_tab==ae_tab && ag2_list==ag_active()){
   int l=(int)(ag3_box[0]*2),r=(int)(ag3_box[2]*2),t=(int)(544-ag3_box[3]*1.7f),b=(int)(544-ag3_box[1]*1.7f);
   int vl=(int)fmaxf(0,ag3_view[0]*2),vr=(int)fminf(960,ag3_view[2]*2),vt=(int)fmaxf(0,544-ag3_view[3]*1.7f),vb=(int)fminf(544,544-ag3_view[1]*1.7f);
   int edges[4][4]={{l,t,r,t+3},{l,b-3,r,b},{l,t,l+3,b},{r-3,t,r,b}};
   GLint old[4];glGetIntegerv(GL_SCISSOR_BOX,old);GLboolean enabled=glIsEnabled(GL_SCISSOR_TEST);glEnable(GL_SCISSOR_TEST);glClearColor(1,.9f,0,1);
   for(int j=0;j<4;j++){int x=edges[j][0]>vl?edges[j][0]:vl,y=edges[j][1]>vt?edges[j][1]:vt,x2=edges[j][2]<vr?edges[j][2]:vr,y2=edges[j][3]<vb?edges[j][3]:vb;by_rect(x,y,x2-x,y2-y);}
   glScissor(old[0],old[1],old[2],old[3]);if(!enabled)glDisable(GL_SCISSOR_TEST);glClearColor(au_clear[0],au_clear[1],au_clear[2],au_clear[3]);
   /* Follow only the visible part of the selected card, outside its outline. */
   int top=t>vt?t:vt, bottom=b<vb?b:vb;
   if(r>vl && l<vr && bottom-top>=24 && l>=30)al_icon(0,l-30,top+(bottom-top-24)/2);
  }
  if(!ae_modal && ae_buttons[4] && objc_probe_frame-ae_btn_seen[4]<=1){int q[4];if(ak14_rect(ae_buttons[4],ae_btn_seen[4],q))al_icon(1,q[0]+q[2]+5,q[1]+(q[3]-24)/2);else al_icon(1,135,455);}
  return;
 }
 if(ad_map && bf_result){
  if(ad_shop)return;
  unsigned frame=objc_probe_frame;
  if(ad_reward==2 || ad_live(4,frame)){al_icon(0,468,498);return;}
  if(ad_reward || ad_next_pending)return;
  if(ad_live(ad_focus,frame)){
   static const int rect[4][4]={{328,335,282,73},{174,137,144,72},{106,222,212,63},{631,180,211,70}};
   int live_rect[4];const int *r=rect[ad_focus];if(ad_focus==0 && ak14_rect(ad_obj[0],ad_seen[0],live_rect))r=live_rect;GLint old[4];glGetIntegerv(GL_SCISSOR_BOX,old);GLboolean enabled=glIsEnabled(GL_SCISSOR_TEST);glEnable(GL_SCISSOR_TEST);glClearColor(1,.9f,0,1);
   by_rect(r[0],r[1],r[2],3);by_rect(r[0],r[1]+r[3]-3,r[2],3);by_rect(r[0],r[1],3,r[3]);by_rect(r[0]+r[2]-3,r[1],3,r[3]);
   glScissor(old[0],old[1],old[2],old[3]);if(!enabled)glDisable(GL_SCISSOR_TEST);glClearColor(au_clear[0],au_clear[1],au_clear[2],au_clear[3]);return;
  }
 }
 if(bp_paused && !( !aw_game && (ca_live(0,objc_probe_frame)||ca_live(1,objc_probe_frame)))){
 by_pause_draw();
 return;}
 if(aw_game){
  /* Only advertise advance while the original nextMessage button is live. */
  if(!bk_enabled && !bf_result && bo_map==bk_map && bo_button && objc_probe_frame-bo_seen<=1){
   int q[4];
   if(ak14_rect(bo_button,bo_seen,q)){
    int x=q[0]+q[2]/2-26,y=q[1]+q[3]+5;
    if(y+24>544)y=q[1]-29;
    if(x<0)x=0;if(x>908)x=908;
    al_icon(0,x,y);al_icon(1,x+28,y);
   }
  }
  return;
 }
 if(!aw_game && cf_current(objc_probe_frame)==cf_layer && cf_layer>=1 && !cf_pointer){cf_draw();return;}
 {
 if((int)objc_probe_frame-cc_menu_seen<=2){
 static const unsigned char cross[]={1,0,0,0,1,0,1,0,1,0,0,0,1,0,0,0,1,0,1,0,1,0,0,0,1};
 GLint box[4];glGetIntegerv(GL_SCISSOR_BOX,box);GLboolean enabled=glIsEnabled(GL_SCISSOR_TEST);glEnable(GL_SCISSOR_TEST);
 al_icon(0,468,498);
 glScissor(box[0],box[1],box[2],box[3]);if(!enabled)glDisable(GL_SCISSOR_TEST);glClearColor(au_clear[0],au_clear[1],au_clear[2],au_clear[3]);}
 return;}

}
