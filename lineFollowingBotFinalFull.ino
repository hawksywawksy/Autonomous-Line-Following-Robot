int in1=8,in2=7,in3=6,in4=5;
int enA=9,enB=10;
int ir1=11,ir2=12,ir3=4,ir4=3;
int out1,out2,out3,out4;
int e;
long long t = 1000;
long long time = millis();
int currState = 0;
int prevState = 0;

void setup() {
  Serial.begin(9600);

  pinMode(in1,OUTPUT);
  pinMode(in2,OUTPUT);
  pinMode(in3,OUTPUT);
  pinMode(in4,OUTPUT);
  pinMode(enA,OUTPUT);
  pinMode(enB,OUTPUT);

  pinMode(ir1,INPUT);
  pinMode(ir2,INPUT);
  pinMode(ir3,INPUT);
  pinMode(ir4,INPUT);

  // Initial state of motors are off
  digitalWrite(in1,LOW);
  digitalWrite(in2,LOW);
  digitalWrite(in3,LOW);
  digitalWrite(in4,LOW);
}

void loop() {
  out1=digitalRead(ir1);
  out2=digitalRead(ir2);
  out3=digitalRead(ir3);
  out4=digitalRead(ir4);

  prevState = currState;

  currState = (out1<<3) | (out2<<2) | (out3<<1) | out4;

  if(prevState == 0b0110 && currState == 0b0000) {
    while(time < time + 50){
      forward();
    }
  } else if(prevState == 0b1001 && currState == 0b0000) {
    while(time < time + 50){
      forward();
    }
  }

  if(out1==1 && out2==0 && out3==0 && out4==1){ //1001-B
    forward();
  } else if(out1==1 && out2==0 && out3==1 && out4==1){  //1011-B
    left1();
  } else if(out1==1 && out2==1 && out3==0 && out4==1){  //1101-B
    right1();
  } else if(out1==0 && out2==0 && out3==0 && out4==1){  //0001-B
    left3();
  } else if(out1==1 && out2==0 && out3==0 && out4==0){  //1000-B
    right3();
  } else if(out1==0 && out2==0 && out3==0 && out4==0){  //0000-W
    left3();
  } else if(out1==0 && out2==1 && out3==1 && out4==0){  //0110-W
    forward();
  } else if(out1==0 && out2==1 && out3==0 && out4==0){  //0100-W
    left1();
  } else if(out1==0 && out2==0 && out3==1 && out4==0){  //0010-W
    right1();
  } else if(out1==1 && out2==1 && out3==1 && out4==0){  //1110-W
    left3();
  } else if(out1==0 && out2==1 && out3==1 && out4==1){  //0111-W
    right3();
  } else if(out1==1 && out2==1 && out3==1 && out4==1){  //1111-B
    left3();
  }
}
//A 1,2 is Left B 3,4 are Right 
// setting wheel directions

void propMan(int err){
  int base=120;
  int kp=40;
  int left=base+(err*kp);
  int right=base-(err*kp);

  left = constrain(left, 0, 255);
  right = constrain(right, 0, 255);
  
  digitalWrite(in1,HIGH);
  digitalWrite(in2,LOW);
  digitalWrite(in3,HIGH);
  digitalWrite(in4,LOW);

  analogWrite(enA,left);
  analogWrite(enB,right);
}
void forward(){
  e=0;

  digitalWrite(in1,HIGH);
  digitalWrite(in2,LOW);
  digitalWrite(in3,HIGH);
  digitalWrite(in4,LOW);

  analogWrite(enA,200);
  analogWrite(enB,200);
}
void right1(){
  e=1;

  propMan(e);
}
void left1(){
  e=-1;

  propMan(e);
}
void right2(){
  e=2;

  propMan(e);
}
void left2(){
  e=-2;

  propMan(e);
}
void right3(){
  e=3;

  propMan(e);
}
void left3(){
  e=-3;

  propMan(e);
}
void nullMovement(){
  digitalWrite(in1,LOW);
  digitalWrite(in2,LOW);
  digitalWrite(in3,LOW);
  digitalWrite(in4,LOW);
}
