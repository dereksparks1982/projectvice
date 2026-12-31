#pragma once
#include <box2d/collision.h>

// Slip-angle and axle-load model adapted from spacejack/carphysics2d (MIT).
struct TireMotion {double lateral=0,yaw=0;};
inline void tireStep(TireMotion &m,double speed,double accel,double steer,double grip,bool brake,double dt){
 if(abs(speed)<.8){
  m.lateral*=max(0.,1.-8*dt);
  m.yaw*=max(0.,1.-8*dt);
  return;
 }
 double angle=steer*.18*clamp(1.-abs(speed)/70.,.35,1.);
 double frontSlip=atan2(m.lateral+1.25*m.yaw,abs(speed))-(speed<0?-angle:angle);
 double rearSlip=atan2(m.lateral-1.25*m.yaw,abs(speed));
 double transfer=clamp(.2*accel*.55/2.5,-.35,.35);
 double frontGrip=grip*.82;
 double rearGrip=grip*(brake?.7:1.18);
 double front=clamp(-5.*frontSlip,-frontGrip,frontGrip)*9.81*(.5-transfer);
 double rear=clamp(-6.3*rearSlip,-rearGrip,rearGrip)*9.81*(.5+transfer);
 m.lateral=clamp(m.lateral+(cos(angle)*front+rear-m.yaw*speed)*dt,-15.,15.);
 m.yaw=clamp(m.yaw+(front-rear)*1.25*dt,-2.8,2.8);
}
