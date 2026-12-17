// Dimensioned reference concept, in mm. Only the deck and straps are print parts.
// Set part to "assembly", "deck", "strap" or a named render group.
part="assembly";
$fn=32;
deckLength=186;
deckWidth=112;
plate=3.6;
axleSpacing=136;
track=166;
wheelDiameter=76;
wheelWidth=34;
hole=3.5;
slotLength=19;
module rounded(l,w,h,r=5){
    hull()for(i=[-1,1],j=[-1,1])
        translate([i*(l/2-r),j*(w/2-r),0]) cylinder(h=h,r=r);
}
module slot(x,y,len,d){
    hull()for(i=[-1,1])translate([x+i*(len-d)/2,y,-1])cylinder(d=d,h=plate+3);
}
module deck(){
    difference(){
        rounded(deckLength,deckWidth,plate,10);
        for(x=[-68,68],y=[-44,44])slot(x,y,slotLength,hole);
        for(x=[-35,35],y=[-42,42])slot(x,y,slotLength,hole);
        for(x=[-48,48],y=[-26,26])slot(x,y,28,4);
        for(x=[-17,17],y=[-22,22])slot(x,y,24,4);
        for(y=[-9,0,9])slot(0,y,33,4);
        for(x=[-83,83],y=[-17,17])translate([x,y,-1])cylinder(d=hole,h=plate+2);
    }
}
module strap(){
    difference(){
        rounded(98,12,3,5);
        for(x=[-42,42])slot(x,0,8,hole);
    }
}
module wheelLocations(){
    for(side=[-1,1],end=[-1,1])translate([end*axleSpacing/2,side*track/2,wheelDiameter/2])
        rotate([-side*90,0,0])children();
}
module rod(a,b,r){
    hull(){translate(a)sphere(r=r,$fn=12);translate(b)sphere(r=r,$fn=12);}
}
module tire(){
    difference(){
        cylinder(d=wheelDiameter-6,h=wheelWidth-3,center=true,$fn=64);
        cylinder(d=43,h=wheelWidth+4,center=true);
    }
    for(k=[0:23],j=[-1,1])rotate([0,0,15*k+(j+1)*2])
        translate([wheelDiameter/2-3.5,0,j*wheelWidth/4])rotate([j*16,0,0])cube([6,6,15],center=true);
}
module rim(){
    difference(){
        cylinder(d=45,h=wheelWidth-2,center=true,$fn=64);
        cylinder(d=37,h=wheelWidth+2,center=true,$fn=64);
    }
    for(k=[0:5])rotate([0,0,k*60])translate([10,0,9])rotate([0,0,12])cube([21,5,7],center=true);
    cylinder(d=15,h=29,center=true);
}
module frame(){
    translate([0,0,58])deck();
    translate([0,0,23])rounded(152,63,5);
    for(x=[-35,35])translate([x,0,23])rounded(12,96,5,4);
    for(x=[-68,68],s=[-1,1]){
        for(z=[30,44])for(j=[-10,10])rod([x+j,s*25,z],[x,s*66,z],3.4);
        translate([x,s*60,38])cube([20,10,29],center=true);
    }
    for(x=[-35,35],s=[-1,1])translate([x,42*s,28])cylinder(h=30,d=9);
    for(x=[-35,35])translate([x,0,20])rotate([0,0,90])strap();
}
module metal(){
    wheelLocations(){
        translate([0,0,15])cylinder(d=9,h=3,$fn=6);
        translate([0,0,-42])cylinder(d=17,h=24);
    }
    for(x=[-35,35],s=[-1,1])translate([x,s*42,61.6])cylinder(h=2,d=7,$fn=6);
    for(i=[0:7],s=[-1,1])translate([-22.5+i*3,s*8,69])cube([1.6,1.6,5]);
    translate([-48,0,69])cube([12,10,6],center=true);
    for(y=[-9,9])translate([62,y,68])cylinder(d=8,h=10);
}
module springs(){
    for(x=[-68,68],s=[-1,1]){
        rod([x,s*58,30],[x,s*31,58],2.3);
        translate([x,s*58,30])rotate([s*44,0,0])
            for(i=[1:8])translate([0,0,i*4])rotate_extrude($fn=24)translate([5,0])circle(r=1.35,$fn=8);
    }
}
module blue(){
    translate([-31,0,65])rounded(45,19,1.8,1);
    translate([-28,-34,65])rounded(37,15,1.8,1);
    for(y=[-20,20])translate([49,y,70])cube([17,6,8],center=true);
    translate([-4,0,39])rounded(96,34,11);
}
module boards(){
    translate([48,0,65])rounded(46,45,1.8,3);
}
module dark(){
    translate([39,0,72])cube([10,28,10],center=true);
    for(i=[0:6])translate([33+i*2,0,79])cube([1,28,13],center=true);
    translate([-31,0,68])rotate([0,0,45])cube([8,8,2],center=true);
    translate([-30,-34,68])cube([14,10,2],center=true);
    for(x=[-35,35])translate([x,0,45])cube([8,39,13],center=true);
    wheelLocations()translate([0,0,-15])cylinder(d=15,h=17);
}
module leads(){
    for(i=[-1,1]){
        rod([-9,i*6,68],[3,i*7,74],1.3);
        rod([3,i*7,74],[26,i*10,68],1.3);
        rod([54,i*20,72],[61,i*30,67],1.4);
        rod([61,i*30,67],[58,i*37,55],1.4);
    }
}
if(part=="deck")deck();
if(part=="strap")strap();
if(part=="frame"||part=="assembly")color("#324357")frame();
if(part=="tires"||part=="assembly")color("#222931")wheelLocations()tire();
if(part=="rims"||part=="assembly")color("#eb9f28")wheelLocations()rim();
if(part=="metal"||part=="assembly")color("#b5bcc2")metal();
if(part=="springs"||part=="assembly")color("#e7663e")springs();
if(part=="boards"||part=="assembly")color("#ac3024")boards();
if(part=="blue"||part=="assembly")color("#246d9c")blue();
if(part=="dark"||part=="assembly")color("#131b22")dark();
if(part=="leads"||part=="assembly")color("#ed6434")leads();
