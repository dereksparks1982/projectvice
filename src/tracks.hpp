#pragma once

// Track layouts in reference-map pixels, shared by the map generator and races.
struct RaceTrack{const char *name;int road,laps,rivals,fee,prize;};
constexpr int trackCount=4,dragTrack=2,mudTrack=3;
constexpr RaceTrack raceTracks[trackCount]={
 {"MANGROVE FIGURE-8",0,2,3,50,250},
 {"PEN CITY OVAL",2,2,3,75,400},
 {"OLD BASE DRAGS",2,1,1,40,150},
 {"GLADES MUD RUN",0,2,3,60,350}};
// Events on the swamp course; B picks one at its start line.
constexpr int mudEventCount=4,duelEvent=3;
constexpr RaceTrack mudEvents[mudEventCount]={
 raceTracks[mudTrack],
 {"BOG SPRINT",0,1,3,40,200},
 {"SWAMP ENDURO",0,5,3,150,1200},
 {"MUD DUEL",0,2,1,100,450}};
// World units from the drag start line to the timing lights.
constexpr double dragDistance=4800;

// The first point is the start line; lap courses end where they began.
inline vector<V> trackCourse(int t){
 if(t==dragTrack)return {{100,767},{36,797}};
 vector<V> course;
 for(int i=0;i<=48;i++){
  double a=(i+(t==mudTrack?24:36))*2*PI/48;
  // The mud run wanders round the swamp in a lumpy loop.
  course.push_back(t==mudTrack?V{425+(20+4*sin(3*a))*cos(a),440+(14+3*sin(4*a))*sin(a)}:
   t?V{575+18*cos(a),242+11*sin(a)}:V{277.5+16*sin(a),318+9*sin(2*a)});
 }
 return course;
}
// Where each start line's access lane meets the public road.
inline V trackGate(int t){
 constexpr double at[trackCount][2]={{261.5,303},{575,213},{100,752},{357,440}};
 return {at[t][0],at[t][1]};
}
inline double trackGap(V p,const vector<V> &course){
 double best=1e18;
 for(size_t i=1;i<course.size();i++){
  V a=course[i-1],d=course[i]-a;
  double u=clamp((p-a).dot(d)/max(1e-9,d.dot(d)),0.,1.);
  best=min(best,(p-a-d*u).len());
 }
 return best;
}

struct AirportSite{const char *name;V a,b,helipad,plane;};
constexpr AirportSite airportSites[]={
 {"PEN CITY INTERNATIONAL",{630,535},{682,535},{655,539},{665,539}},
 {"MANGROVE AIRSTRIP",{230,276},{267,276},{240,279},{253,279}},
 {"KEYS AIRFIELD",{100,767},{36,797},{82,778},{90,774}}
};
inline bool airportReserve(V p){
 for(const auto &site:airportSites){
  V d=site.b-site.a;
  double t=clamp((p-site.a).dot(d)/d.dot(d),0.,1.);
  if((p-site.a-d*t).len()<4||(p-site.helipad).len()<2||(p-site.plane).len()<2)return true;
 }
 return false;
}
