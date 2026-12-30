#include "zen.c"
// DECAY=n lowers the learning rate linearly to 3% of its base over a run's last n updates.
#ifndef DECAY
#define DECAY 0
#endif
// AVERAGE=n also keeps a running average of the playing network, with a time constant of n updates, and saves that as
// the model. Play and training never use it. It takes the place of a decayed finish.
#ifndef AVERAGE
#define AVERAGE 0
#endif
#if AVERAGE
static Net average;
static void follow(void){float *a=(float*)&average;const float *b=(const float*)&s.target;for(int i=0;i<(int)(sizeof(Net)/4);i++)a[i]+=(b[i]-a[i])/AVERAGE;}
#define MODEL average
#else
#define MODEL s.target
#endif
// The environment variable TRAIN_RATE replaces the base rate for one invocation, so a driver can schedule it.
// TRAIN_STOP=n saves the state and exits after update n, leaving the rest of ROUNDS (and its decay) for a later resume.
static float startRate=RATE;
static float rateAt(int r,int rounds){
 int late=r-(rounds-DECAY);
 return DECAY && late>0?startRate*(1-.97f*late/(float)(DECAY?DECAY:1)):startRate;
}
int main(int argc,char**argv){
 if(argc==2 && strcmp(argv[1],"--config")==0){
   printf("{\"width\":%d,\"cap\":%d,\"clock\":%d,\"rolling\":%d,\"sliding\":%d,\"sym\":%d,\"decay\":%d,\"spatial\":%d,\"deep\":%d,\"bandrows\":%d,\"delta\":%d,\"rate\":%g,\"expect\":%d,\"model_bytes\":%zu",
          WIDTH,CAP,CLOCK,ROLL,SLIDING,SYM,DECAY,SPATIAL,DEEP,SPATIAL||SLIDING?0:BANDROWS,DELTA,baseRate,EXPECT,sizeof(Net));
   // only when changed, so that pools saved before these settings existed still match
   if(N!=1000||MINI!=100||TRACE!=.875f||MIRROR)printf(",\"batch\":%d,\"mini\":%d,\"trace\":%g,\"mirror\":%d",N,MINI,TRACE,MIRROR);
   if(NESFIRST)printf(",\"nesfirst\":%d",NESFIRST);
   if(CENTRED)printf(",\"centred\":1");
   if(Streams!=64||FOLLOW!=.1f)printf(",\"streams\":%d,\"follow\":%g",Streams,(double)(FOLLOW));
   if(AVERAGE)printf(",\"average\":%d",AVERAGE);
   if(!STAGGER)printf(",\"stagger\":0");
   if(COLUMNS)printf(",\"columns\":%d",COLUMNS);
   if(THREADS>1)printf(",\"threads\":%d",THREADS);
   if(EPOCHS!=3||RESTART||SURVIVAL!=.1f||!BUMPS||PLAINADAM)printf(",\"epochs\":%d,\"restart\":%d,\"survival\":%g,\"bumps\":%d,\"plainadam\":%d",EPOCHS,RESTART,(double)(SURVIVAL),BUMPS,PLAINADAM);
#if SPREAD
   printf(",\"spread\":%d,\"spreadweight\":%g,\"headrate\":%g",Atoms,(double)(SPREADWEIGHT),(double)(HEADRATE));
#endif
#if SPATIAL
   if(ATTENTION)printf(",\"attention\":%d",ATTENTION);
#if ATTENTION
   printf(",\"knows\":%d,\"heads\":%d,\"work\":%d,\"hid\":%d",KNOWS,HEADS,WORK,HID);
#endif
   if(HEADINIT!=.1f)printf(",\"headinit\":%g",(double)(HEADINIT));
   if(!RESIDUAL||LEAK!=.05f)printf(",\"residual\":%d,\"leak\":%g",RESIDUAL,(double)(LEAK));
#endif
   if(HARD)printf(",\"hard\":%d,\"hardleft\":%d,\"hardgap\":%d,\"hardclose\":%d,\"hardrun\":%d,\"correct\":%g",HARD,HARDLEFT,HARDGAP,HARDCLOSE,HARDRUN,(double)(CORRECT));
   if(TEN)printf(",\"ten\":1");
   if(LASTI)printf(",\"lasti\":1");
   if(LOOK)printf(",\"look\":%d,\"lookgap\":%g,\"lookkeep\":%d,\"lookmass\":%g,\"lookplay\":%d",LOOK,(double)(LOOKGAP),LOOKKEEP,(double)(LOOKMASS),LOOKPLAY);
   if(LABELS)printf(",\"labels\":1");
   if(MID)printf(",\"mid\":%d",MID);
   if(EMPTY)printf(",\"empty\":%d",EMPTY);
   if(LIFE)printf(",\"life\":%d,\"lifefrom\":%d",LIFE,LIFEFROM);
   if(LOOKDEEPER)printf(",\"lookdeeper\":%d",LOOKDEEPER);
   puts("}");
   return 0;
 }
 // train SEED ROUNDS, or train --resume STATE ROUNDS to continue a finished run to ROUNDS
 // updates in total. Resuming appends to the run's training.csv, which must be in the working
 // directory, and continues its elapsed time and cumulative counters.
 int resume=argc==4 && strcmp(argv[1],"--resume")==0;
 assert(argc==3 || resume);int rounds=atoi(argv[resume?3:2]),done=0;assert(rounds>0&&rounds%4==0&&rounds>=DECAY);
 // RAMP=n: the rate rises from nothing over the run's first n updates. Adam starts without its averages, so a finished network's first steps (FROM) are too long.
 int ramp=getenv("RAMP")?atoi(getenv("RAMP")):0;
 int end=getenv("TRAIN_STOP")?atoi(getenv("TRAIN_STOP")):rounds;assert(end>0&&end%4==0&&end<=rounds);
 double start=now();int stalled=0;
 if(getenv("TRAIN_RATE")){startRate=strtof(getenv("TRAIN_RATE"),NULL);assert(startRate>0&&startRate<=baseRate);}
 if(resume){
  initTables();initBasis();
  FILE *f=fopen(argv[2],"rb");assert(f);
  assert(fread(&s,sizeof s,1,f)==1 && fread(live,sizeof live,1,f)==1 &&
  fread(stream,sizeof stream,1,f)==1 && fread(&shuffle,sizeof shuffle,1,f)==1 &&
  fread(&donors,sizeof donors,1,f)==1 && fread(phase,sizeof phase,1,f)==1 &&
  fread(&cursor,sizeof cursor,1,f)==1 && fread(&done,sizeof done,1,f)==1);
#if SYM==4 || SYM==5 || MIRROR || SIDE
  assert(fread(&coins,sizeof coins,1,f)==1);
#endif
#if AVERAGE
  assert(fread(&average,sizeof average,1,f)==1);
#endif
#if HARD
  assert(fread(&hard,sizeof hard,1,f)==1);
#endif
#if SPREAD
  assert(fread(&spread,sizeof spread,1,f)==1);
#endif
  assert(fgetc(f)==EOF);
  assert(!fclose(f));assert(done<end);
  build(&s.net,&online);build(&s.target,&slow);
  FILE *log=fopen("training.csv","r");assert(log);
  char line[256];int u=0;double sec=0;long long topouts;assert(fgets(line,sizeof line,log));
  while(fgets(line,sizeof line,log)){
   assert(sscanf(line,"%d,%lf,%*d,%lld,%*d,%*d,%lld",&u,&sec,&topouts,&empty_visits)==4);
   train_deaths+=topouts;stalled=topouts==N?stalled+1:0;
  }
  assert(!fclose(log));assert(u==done);
  start-=sec;
 }else{
  init(strtoul(argv[1],NULL,10));
  // FROM=file starts a new run from that network's weights, with everything else new. For a run with another goal, as TEN after Tetrises.
  if(getenv("FROM")){FILE*f=fopen(getenv("FROM"),"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);}
#if AVERAGE
  average=s.target;
#endif
 }
#if TEN
 tenSetup();
#endif
#if TEN && KINDDEALS && TEACHER
 guestsOpen();assert(guests);
#endif
#if LABELS
 labelsOpen();
#endif
#if MID
 freeze();
#endif
#if TENSEARCH
 seekSetup();
#endif
#if LOOK || (TEN && KINDDEALS && TENAHEAD) // after the piece tables are made, which it reads
 assert(getenv("PRUNER_NET")&&prunerLoad(getenv("PRUNER_NET")));
#endif
 FILE *logfile=fopen("training.csv",resume?"a":"w");assert(logfile);
 if(!resume)fprintf(logfile,"update,seconds,points,topouts,tetrises,height_sum,empty_visits\n");
 for(int r=done+1;r<=end;r++){
  long long before=train_deaths;
  learningRate=rateAt(r,rounds);if(r<ramp)learningRate*=(float)r/ramp;adamStep=(r-1L)*EPOCHS*(N/MINI);
#if NESFIRST
  payLikeNes(r<=NESFIRST);
#endif
#if LIFE
  deathCosts=r>LIFEFROM?LIFE:0;
#endif
#if LABELS
  label.step=(r-1ul)*EPOCHS*(N/MINI)*label.per;
#endif
#if TEN && KINDDEALS && TENAHEAD
  aheadAge=r;
#endif
  train();
#if AVERAGE
  follow();
#endif
  stalled=train_deaths-before==N?stalled+1:0;
  if(stalled>=100){printf("collapsed,%d\n",r);return 42;}
  double elapsed=now()-start;
  fprintf(logfile,"%d,%.6f,%d,%lld,%d,%d,%lld\n",r,elapsed,points,train_deaths-before,quads,heights,empty_visits);
#if HARD
  if(r%100==0){printf("hard,%d,%.4f,%.4f,%d\n",r,hard.ordinary,hard.training,hard.count);fflush(stdout);}
#endif
#if TENSEARCH
  if(r==end)printf("searched,%d,%.4f,%.4f\n",r,(double)seekLooked/seekMoves,(double)seekOther/seekMoves); // share of moves searched, and played otherwise than without
#if TENLESSON
  if(r==end){double m=lessonSum/lessons;printf("lesson,%d,%.4f,%.4f,%.4f\n",r,(double)lessons/((end-done)*(double)N),m,sqrt(lessonSquares/lessons-m*m));} // share of boards, what looking further adds to the logarithm, and its spread
#endif
#endif
#if LOOK
  if(r==end)printf("look,%d,%.2f,%.2f\n",r,(double)lookedAt/((end-done)*(double)N*7),(double)replyValues/lookedAt/7); // landings a piece, replies a landing and piece
#endif
  if(r==end || r%1000==0 || r==10 || r==25 || r==50 || r==100 || r==200 || r==400 || r==800){
   assert(!fflush(logfile));
#if !ATTENTION && SPATIAL && !RESIDUAL
   memset(MODEL.residual,0,sizeof MODEL.residual); // never trained, so programs built with the layer must get nothing from it
#endif
   char name[80];sprintf(name,"model-%d.bin",r);
   FILE *out=fopen(name,"wb");assert(out && fwrite(&MODEL,sizeof(Net),1,out)==1);
   assert(!fclose(out));
   printf("%d,%.4f,%lld\n",r,elapsed,train_deaths);fflush(stdout);
  }
 }
 FILE *f=fopen("state.bin","wb");assert(f);
 assert(fwrite(&s,sizeof s,1,f)==1 && fwrite(live,sizeof live,1,f)==1 &&
 fwrite(stream,sizeof stream,1,f)==1 && fwrite(&shuffle,sizeof shuffle,1,f)==1 &&
 fwrite(&donors,sizeof donors,1,f)==1 && fwrite(phase,sizeof phase,1,f)==1 &&
 fwrite(&cursor,sizeof cursor,1,f)==1 && fwrite(&end,sizeof end,1,f)==1);
#if SYM==4 || SYM==5 || MIRROR || SIDE
 assert(fwrite(&coins,sizeof coins,1,f)==1);
#endif
#if AVERAGE
 assert(fwrite(&average,sizeof average,1,f)==1);
#endif
#if HARD
 assert(fwrite(&hard,sizeof hard,1,f)==1);
#endif
#if SPREAD
 assert(fwrite(&spread,sizeof spread,1,f)==1);
#endif
 assert(!fclose(f));assert(!fclose(logfile));
}
