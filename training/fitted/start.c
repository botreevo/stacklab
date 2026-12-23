// Start self-play from a finished network: usage: start SEED MODEL.bin DIR [SCALE]. SCALE multiplies the value's last weights. DIR gets a state.bin for `train --resume` and
// tools/carry.py, with empty boards (and with RESTART=2 their clocks spread over the game, so that updates see all of it), that seed's pieces and a fresh optimiser, and an empty training.csv.
#include "../src/zen.c"
int main(int argc,char **argv){
  assert(argc==4||argc==5); init(strtoul(argv[1],0,10)); if(RESTART==2)for(int i=0;i<Streams;i++)phase[i]=TEN?10*(2+i%9):CAP-i*CAP/Streams; FILE *f=fopen(argv[2],"rb"); assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF); fclose(f); if(argc==5)for(int j=0;j<(int)(sizeof s.net.out/4);j++)s.net.out[j]*=strtof(argv[4],0); s.target=s.net;
  char name[512]; int rounds=0; snprintf(name,sizeof name,"%s/state.bin",argv[3]); f=fopen(name,"wb"); assert(f);
  assert(fwrite(&s,sizeof s,1,f)==1&&fwrite(live,sizeof live,1,f)==1&&fwrite(stream,sizeof stream,1,f)==1&&fwrite(&shuffle,sizeof shuffle,1,f)==1&&
    fwrite(&donors,sizeof donors,1,f)==1&&fwrite(phase,sizeof phase,1,f)==1&&fwrite(&cursor,sizeof cursor,1,f)==1&&fwrite(&rounds,sizeof rounds,1,f)==1); assert(!fclose(f));
  snprintf(name,sizeof name,"%s/training.csv",argv[3]); f=fopen(name,"w"); assert(f); fprintf(f,"update,seconds,points,topouts,tetrises,height_sum,empty_visits\n"); fclose(f);
}
