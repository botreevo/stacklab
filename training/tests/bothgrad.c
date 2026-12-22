// backBoth's gradients of e*value + d*risk output against central differences, for the shape it is built with.
#define TESTING
#include "../src/both.c"
int main(void){
 init(7);chance.state=5;price=20000;for(int j=0;j<Last;j++)s.net.win[j]=.1f*(float)(uniform(&shuffle)-.5);build(&s.net,&online);
 for(int r=0;r<3;r++)collectBoth();
 int seen=0,off=0;const int size=sizeof(Net)/sizeof(float);
 for(int k=0;k<40;k++){
  const Board *b=&buf[k*17].b;Cache c;Net g={0};Table dt={0};const float e=.7f,d=-.4f;
  forward(b,&s.net,&online,&c);backBoth(&c,e,d,&g,&dt,b);kernelGradient(&g,&dt);
  for(int t=0;t<60;t++){
   int i=(int)(uniform(&shuffle)*size);float *w=(float*)&s.net+i,old=*w;double v[3];const float h=.004f;
   for(int q=0;q<3;q++){*w=old+(q-1)*h;build(&s.net,&online);double y=forward(b,&s.net,&online,&c);v[q]=e*y+d*logit(&s.net,&c);}
   *w=old;build(&s.net,&online);
   // Skip a step that crosses a kink of the leaky units: there the two one-sided slopes differ.
   double got=((float*)&g)[i],left=(v[1]-v[0])/h,right=(v[2]-v[1])/h,want=(left+right)/2;
   if(fabs(want)<1e-2||fabs(left-right)>.02*fabs(want))continue;
   seen++;off+=fabs(got-want)>.03*fabs(want);
  }
 }
 printf("gradients of both outputs: %d of %d weights off by over 3%%\n",off,seen);assert(!off&&seen>200);
}
