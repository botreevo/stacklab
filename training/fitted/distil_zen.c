// Fit the Zen trainer's own network to the generator's values, with distil.c's boards and loss, so
// that self-play can carry on from it. Build with the trainer's flags (SPATIAL=1 WIDTH=16 CAP=340).
// usage: distil_zen SEED STEPS TEACHER.weights OUT_DIR
// With AVERAGE=1 (make distil-average) the teacher is the mean of the generator, named by GENERATOR_NET, and the
// Zen network TEACHER.bin. WIDTH, ROWF, COLF and HID may then give the student a larger shape than that network's.
// Writes model.bin for eval and race, and a state.bin and training.csv for `train --resume state.bin ROUNDS`.
// FROZEN=n collects n decisions first and trains only on those, in a new order on each pass. The boards then can't
// come from the student as it learns. OWN=0 leaves its boards out (half of them); OWN=net.bin takes them from the
// play of that finished network instead. OWN=0 without FROZEN gives fresh boards from the teacher alone.
// DUMP=file also writes every decision trained on, for fit.py, and the starting weights to init.bin.
// SAVE=n (not with FROZEN or DUMP) keeps everything in OUT_DIR/fit.save every n steps, and goes on from it if it's there: the same result as without a stop.
// INIT=net.bin starts from that network, of the student's own shape, and not from random weights.
// PEAK is the highest learning rate, .002 unless given. A start from INIT may want less.
// KEEP=1 learns from every landing instead of a random share of the poor ones, so that fit.py can match it.
#include "../src/zen.c"
// One decision as in frozen_read.c. Labels are rounded to what the file holds, so that fit.py learns from the same ones.
static void dump(FILE *f,const Board *b,int left,int piece,int n,float *y,const Board *a){
 uint16_t rows[20],l=left;for(int i=0;i<20;i++)rows[i]=b->rows[i];
 uint8_t two[2]={piece,n};uint32_t game=0;float top=-INFINITY;
 for(int i=0;i<n;i++)if(!a[i].finished&&left>1&&y[i]>top)top=y[i];
 if(!isfinite(top))top=0;
 assert(fwrite(rows,40,1,f)==1&&fwrite(&l,2,1,f)==1&&fwrite(two,2,1,f)==1&&fwrite(&game,4,1,f)==1&&fwrite(&top,4,1,f)==1);
 for(int i=0;i<n;i++){_Float16 d=0;if(!a[i].finished&&left>1){d=top-y[i];y[i]=top-(float)d;}assert(fwrite(&d,2,1,f)==1);}
}
#ifndef RACE_H
#define RACE_H CAP
#endif
#if AVERAGE
void average_load(char *); float average_value(const void *,int);
#endif
int gen_load(const char *); float gen_value(const uint32_t *,const uint16_t *,int);
enum { Decisions=64, Slots=4096, LEFTOVER=4*RACE_H>1300?4*RACE_H-1300:0 };
static float teach(const Board *b,int n){ // pieces left to lines left as in src/race.c
  if(b->finished||!n) return 0;
#if AVERAGE
  return average_value(b,n);
#endif
  int c=4*n-LEFTOVER; for(int i=0;i<20;i++) c+=__builtin_popcount(b->rows[i]);
  c/=10; return .001f*gen_value(b->cols,b->rows,c>130?130:c<1?1:c);
}
typedef struct { Board b; int n; Pieces p; int by; } Slot; // by: 0 teacher, 1 teacher with random moves, 2 and 3 student
int main(int argc,char **argv){
  assert(argc==5); float peak=getenv("PEAK")?atof(getenv("PEAK")):.002f; unsigned seed=atoi(argv[1]); int steps=atoi(argv[2]); init(seed);
#if AVERAGE
  average_load(argv[3]);
#else
  assert(gen_load(argv[3]));
#endif
 
  // Hidden unit 0 starts as pieces left, worth about 27,500 over a race, so the level needn't be learned.
  for(int i=0;i<=F-1;i++) s.net.dense[i][0]=0;
  for(int i=0;i<=D;i++) s.net.residual[i][0]=0;
  for(int j=0;j<D;j++) s.net.residual[0][j]=0;
  s.net.dense[Spatial+14][0]=5; s.net.out[0]=5.5f*CAP/340; 
  if(getenv("INIT")){ FILE *f=fopen(getenv("INIT"),"rb"); assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF); fclose(f); }
  build(&s.net,&online);
  const char *own=getenv("OWN");int frozen=getenv("FROZEN")?atoi(getenv("FROZEN")):0,players=own&&!strcmp(own,"0")?2:4,other=own&&players==4;
 assert(!frozen||own);
 FILE *out=getenv("DUMP")?fopen(getenv("DUMP"),"wb"):0;int keepAll=getenv("KEEP")!=0;assert(out||!getenv("DUMP"));
 if(out){uint32_t kind=0;uint64_t many=(uint64_t)steps*Decisions;assert(fwrite("TSF1",4,1,out)==1&&fwrite(&kind,4,1,out)==1&&fwrite(&many,8,1,out)==1);}
 if(out){char path[512];snprintf(path,sizeof path,"%s/init.bin",argv[4]);FILE *f=fopen(path,"wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1&&!fclose(f));}
 if(other){ FILE *f=fopen(own,"rb"); assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF); fclose(f); build(&s.target,&slow); }
 Slot *set=frozen?malloc(frozen*sizeof *set):0; int *order=frozen?malloc(frozen*sizeof *order):0; assert(!frozen||(set&&order));
 Pieces mix={seed*6007u+5}; int gather=(frozen+Decisions-1)/Decisions;
 static Slot slot[Slots]; Pieces g={seed*7919u+17}; double t0=now(),lc=0,ll=0,lr=0; long count=0;
  for(int i=0;i<Slots;i++) slot[i]=(Slot){.n=1+(int)(uniform(&g)*RACE_H),.p={seed*100003u+7*i+1},.by=i%players};
  static Net grad; static Table dt; static Cache c[200];
  int every=getenv("SAVE")?atoi(getenv("SAVE")):0,from=1-gather; char save[512],part[520]; snprintf(save,sizeof save,"%s/fit.save",argv[4]); snprintf(part,sizeof part,"%s.tmp",save);
  assert(!every||(!frozen&&!out)); double before=0; FILE *kept=every?fopen(save,"rb"):0;
  if(kept){ int head[3]; assert(fread(head,sizeof head,1,kept)==1&&head[1]==(int)seed&&head[2]==steps&&fread(&s,sizeof s,1,kept)==1&&fread(slot,sizeof slot,1,kept)==1&&
    fread(&lc,8,1,kept)==1&&fread(&ll,8,1,kept)==1&&fread(&lr,8,1,kept)==1&&fread(&count,sizeof count,1,kept)==1&&fread(&before,8,1,kept)==1&&fgetc(kept)==EOF);
    fclose(kept); from=head[0]+1; t0-=before; build(&s.net,&online); }
  for(int step=from;step<=steps;step++){
    memset(&grad,0,sizeof grad); memset(&dt,0,sizeof dt);
    for(int j=0;j<Decisions;j++){
      long at=(long)(step+gather-!!gather)*Decisions; int store=step<=0; if(store&&at+j>=frozen) break;
      Slot *z=slot+(at+j*61)%Slots,again; Pieces *p=&z->p;
      if(store) set[at+j]=*z;
      else if(frozen){
        long k=((long)(step-1)*Decisions+j)%frozen;
        if(!k){ for(int i=0;i<frozen;i++) order[i]=i; for(int i=frozen-1;i>0;i--){ int q=uniform(&mix)*(i+1),t=order[i]; order[i]=order[q]; order[q]=t; } }
        again=set[order[k]]; z=&again; p=&z->p;
      }
      Board a[MAXC]; float y[200],e[200],w[200];
      int piece=nextPiece(p),n=choices(&z->b,piece,a),bt=0,bs=0; float ut=-INFINITY,us=-INFINITY,ub=0; double W=0,mean=0; assert(n<=200);
      if(out){ for(int i=0;i<n;i++) y[i]=a[i].finished||z->n<2?0:teach(a+i,z->n-1); if(!store) dump(out,&z->b,z->n,piece,n,y,a); }
      for(int i=0;i<n;i++){
        float r=.001f*(a[i].score-z->b.score); if(!out) y[i]=0; e[i]=w[i]=0;
        if(!a[i].finished&&z->n>1){ a[i].horizon=z->n-1; if(!out) y[i]=teach(a+i,z->n-1); if(!store) e[i]=forward(a+i,&s.net,&online,c+i)-y[i]; else if(other&&z->by>=2) e[i]=forward(a+i,&s.target,&slow,c+i)-y[i]; w[i]=1; }
        float u=r+y[i]; if(u>ut){ ut=u; bt=i; } if(u+e[i]>us){ us=u+e[i]; bs=i; ub=u; }
      }
      if(!store){
      for(int i=0;i<n;i++) if(w[i]>0){ w[i]=.05f+expf((.001f*(a[i].score-z->b.score)+y[i]-ut)/.3f); W+=w[i]; mean+=w[i]*e[i]; }
      if(W>0){ mean/=W; ll+=mean*mean; for(int i=0;i<n;i++) if(w[i]>0){
        float d=e[i]-mean,keep=w[i]>.25f||keepAll?1:w[i]/.25f; lc+=w[i]/W*d*d;
        // The survival head has no teacher: passing its own output as the label leaves it alone.
        if(uniform(frozen?&mix:p)<keep) back(c+i,(float)(w[i]/W*(d+.1*mean)/Decisions/keep),probability(&s.net,c+i),&grad,&dt,a+i); } }
      if(n){ lr+=ut-ub; count++; }
      if(frozen) continue;
      }
      int k=z->by>=2?bs:bt; if(z->by==1&&uniform(p)<.05) k=(int)(uniform(p)*n);
      if(!n||a[k].finished||--z->n==0){ z->b=(Board){0}; z->n=RACE_H; } else z->b=a[k];
    }
    if(step<=0) continue;
    kernelGradient(&grad,&dt);
    learningRate=peak*(step<500?step/500.f:1)*(.02f+.98f*.5f*(1+cosf((float)M_PI*step/steps)));
    update(&grad);
    if(step%(steps/10)==0){ printf("step %d %.0fs centred %.1f level %.1f regret %.2f\n",step,now()-t0,1000*sqrt(lc/count),1000*sqrt(ll/count),1000*lr/count); fflush(stdout); lc=ll=lr=count=0; }
    if(every&&step%every==0){ int head[3]={step,(int)seed,steps}; before=now()-t0; FILE *f=fopen(part,"wb"); assert(f&&fwrite(head,sizeof head,1,f)==1&&fwrite(&s,sizeof s,1,f)==1&&fwrite(slot,sizeof slot,1,f)==1&&
      fwrite(&lc,8,1,f)==1&&fwrite(&ll,8,1,f)==1&&fwrite(&lr,8,1,f)==1&&fwrite(&count,sizeof count,1,f)==1&&fwrite(&before,8,1,f)==1&&!fclose(f)&&!rename(part,save)); }
  }
  if(out) assert(!fclose(out));
  s.target=s.net; build(&s.target,&slow); char name[512]; FILE *f; int rounds=0;
  snprintf(name,sizeof name,"%s/model.bin",argv[4]); f=fopen(name,"wb"); assert(f&&fwrite(&s.target,sizeof(Net),1,f)==1); fclose(f);
  // Same order as src/pool.c, with fresh boards and no updates done.
  snprintf(name,sizeof name,"%s/state.bin",argv[4]); f=fopen(name,"wb"); assert(f);
  assert(fwrite(&s,sizeof s,1,f)==1&&fwrite(live,sizeof live,1,f)==1&&fwrite(stream,sizeof stream,1,f)==1&&fwrite(&shuffle,sizeof shuffle,1,f)==1&&
    fwrite(&donors,sizeof donors,1,f)==1&&fwrite(phase,sizeof phase,1,f)==1&&fwrite(&cursor,sizeof cursor,1,f)==1&&fwrite(&rounds,sizeof rounds,1,f)==1); fclose(f);
  snprintf(name,sizeof name,"%s/training.csv",argv[4]); f=fopen(name,"w"); fprintf(f,"update,seconds,points,topouts,tetrises,height_sum,empty_visits\n"); fclose(f);
}
