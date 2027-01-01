#include "World/LQQuarter.h"

void ALQOldStreet::Buildings()
{
    using namespace LQDistrict;
    FBatch* Walls[]={Facade(0x30434b),Facade(0x375659),Facade(0x243642),Facade(0x495a63),Facade(0x4b4d55)};
    auto* Shutter=Batch(0x203139,.07);
    auto* LitPane=Batch(0x76aea9,.39);
    auto* SignGlow=Batch(0x9fd5c9,.78);
    auto* WarmSign=Batch(0xffd698,.97);
    auto* DarkSign=Batch(0x0b252a,.08);
    auto* Glass=Batch(0x091526,.09);
    auto* Amber=Batch(0xffce91,.72);
    auto* Aqua=Batch(0x76ccc5,.52);
    auto* Roof=Batch(0x263e47,.085);
    auto* White=Batch(0xb2f6eb,2.45);
    for (double S:{-1.,1.})
    {
        for(int I=0;I<13;++I)
        {
            const double X=-315+I*795;
            const double Y=S*958;
            const int Storeys=Dice.RandRange(5,9)-(I>9?2:0);
            const double H=392+Storeys*314;
            auto* Wall=Walls[Dice.RandRange(0,4)];
            Box(Wall,{X,Y+S*581,H/2},{789,1212,H});
            Box(Batches[NightInk],{X,Y+S*580,H},{813,1240,38});
            Box(Batches[Iron],{X-130,Y+S*327,H+144},{314,332,276});
            for(int K=0;K<Storeys;++K)
            {
                const double H0=410+314*K;
                Box(Batches[Iron],{X,Y-S*45,H0},{796,71,13});
                if (I%3==0) { Box(Batches[Rock],{X-82,Y-S*36,H0+146},{29,33,307}); }
                for (int J=0;J<3;++J)
                {
                    const double WX=X+247*(J-1);
                    Box(Batches[NightInk],{WX,Y-S*33,H0+145},{180,18,191});
                    const int Choice=Dice.RandRange(0,9);
                    Box(Choice>8 && I>7?Amber:Choice>=8?Aqua:Choice==5?LitPane:Glass,{WX,Y-S*46,H0+145},{162,12,160});
                    Box(Wall,{WX,Y-S*56,H0+145},{7,10,166});
                    Box(Wall,{WX,Y-S*56,H0+175},{170,10,7});
                    Box(Batches[Rock],{WX,Y-S*59,H0+58},{194,39,12});
                    if ((J+K+I)%4==0)
                    {
                        Box(Batches[Iron],{WX+77,Y-S*76,H0+88},{89,56,65});
                        for(int N=0;N<6;++N) { Box(Batches[NightInk],{WX+73,Y-S*105,H0+69+N*8},{60,6,4}); }
                    }
                }
                if(K%3==1)
                {
                    Box(Batches[Iron],{X,Y-S*96,H0+6},{715,142,18});
                    Box(Batches[NightInk],{X,Y-S*163,H0+108},{736,6,8});
                    for(int N=0;N<27;++N) { Box(Batches[NightInk],{X-352+N*27,Y-S*163,H0+56},{5,5,105}); }
                }
            }
            if(I>1 && (I+int(S))%3==0)
            {
                const double Offset=S<0?148.:-175.;
                Box(Batches[Iron],{X+Offset,Y-S*190,246},{109,23,10});
                for(double End:{-48.,48.})
                {
                    Beam(Batches[Iron],{X+Offset+End,Y-S*190,247},{X+Offset+End,Y-S*122,287},4);
                }
                Box(Amber,{X+Offset,Y-S*190,239},{97,7,4});
                LightAt({X+Offset,Y-S*241,194},FLinearColor(1,.46,.16),2650,468);
            }
            Box(Batches[NightInk],{X,Y-S*43,190},{746,40,362});
            for(int N=0;N<2;++N)
            {
                const double Mid=X+(N?178:-178);
                if((N+I)%3)
                {
                    Box(Shutter,{Mid,Y-S*66,153},{327,15,279});
                    for (int K=0;K<24;++K) { Box(Batches[Iron],{Mid,Y-S*77,22.+K*11.4},{321,8,4}); }
                }
                else
                {
                    Box(Glass,{Mid,Y-S*70,160},{310,17,269});
                    for(int J=-2;J<=2;++J)
                    {
                        Box(I%3==0?LitPane:Glass,{Mid+60*J,Y-S*82,221},{54,5,94});
                        Box(Batches[Iron],{Mid+60*J,Y-S*82,82},{54,6,103});
                        Box(Batches[NightInk],{Mid+60*J,Y-S*85,220},{4,4,104});
                    }
                }
            }
            Box(Batches[I%3?Iron:Oak],{X,Y-S*91,329},{722,91,97});
            Box(Batches[Bronze],{X,Y-S*141,369},{728,9,6});
            Box(Roof,{X,Y-S*134,280},{749,166,12},FRotator(0,0,-14*S));
            for(int J=-14;J<=14;++J)
            {
                Box(Batches[NightInk],{X+J*25,Y-S*142,283},{5,166,10},FRotator(0,0,-14*S));
            }
            if(I>1)
            {
                const bool Vertical=I%4==0 || (I%3==1 && S>0);
                const double SX=X+271,SY=Y-S*(Vertical?154:194);
                const double Z=Vertical?607:Dice.FRandRange(438,534);
                const double W=Vertical?95:192,Size=Vertical?265:78;
                auto* Lamp=I%5==0?WarmSign:SignGlow;
                const bool Invert=(I+int(S))%3==0;
                Box(Batches[NightInk],{SX,SY,Z},{38,W+13,Size+16});
                for (double Side:{-1.,1.})
                {
                    Box(Invert?DarkSign:Lamp,{SX+Side*20,SY,Z},{5,W,Size});
                    if (Side>0) { continue; }
                    auto* SignInk=Invert?Lamp:DarkSign;
                    const TCHAR* Names[]={TEXT("山海"),TEXT("川月"),TEXT("白水"),TEXT("春日"),TEXT("青山"),
                        TEXT("日光"),TEXT("三木"),TEXT("明月"),TEXT("小川"),TEXT("云中"),TEXT("千叶"),TEXT("花田")};
                    const int Index=(I+(S>0?6:0))%12;
                    TextSign(SignInk,{SX-25,SY,Z},Names[Index],Vertical?60:46,Vertical);
                    for(double D:{-1.,1.})
                    {
                        if (Vertical) { Box(SignInk,{SX-24,SY,Z+D*102},{3,56,2}); }
                        else { Box(SignInk,{SX-24,SY+D*80,Z},{3,2,45}); }
                    }
                }
                for(double D:{-1.,1.}) { Box(Batches[Iron],{SX,SY+S*101,Z+D*(Size*.32)},{12,202,11}); }
            }
            for(int K=-2;K<=2;++K)
            {
                Box(Batches[Iron],{X+K*130,Y-S*145,310},{96,7,3});
                Box(Batches[Iron],{X+K*130,Y-S*145,344},{96,7,3});
            }
            Box(Batches[Iron],{X-372,Y-S*98,539},{18,18,1063});
            for(int N=0;N<5;++N)
            {
                Box(Batches[Rock],{X-372,Y-S*98,194.+N*175},{23,23,15});
            }
            for(int N=0;N<6;++N)
            {
                const double Offset=Dice.FRandRange(-352,352);
                Box(Batches[N%2?Iron:Rock],{X+Offset,S*Dice.FRandRange(576,796),15},
                    {Dice.FRandRange(9,42),Dice.FRandRange(7,29),Dice.FRandRange(4,18)},FRotator(0,Dice.FRandRange(0,180),-8));
            }
        }
        for(int I=0;I<8;++I)
        {
            const double X=1670+I*1050+(S>0?405:0);
            const V Q(X,S*738,0);
            Beam(Batches[NightInk],Q,Q+V(0,0,476),14);
            Beam(Batches[Iron],Q+V(0,0,447),Q+V(0,-S*131,492),11);
            Box(Batches[NightInk],Q+V(0,-S*137,484),{40,95,21});
            Box(White,Q+V(0,-S*137,472),{36,79,6});
            LightAt(Q+V(0,-S*160,431),FLinearColor(.12f,.83f,.81f),12200,1080);
            if (I%2==0) { Box(Batches[Bronze],Q+V(0,0,68),{29,28,114}); }
        }
    }
    for(int I=0;I<5;++I)
    {
        for(int J=0;J<3;++J)
        {
            V Last=V::ZeroVector;
            for(int K=0;K<=20;++K)
            {
                const double Y=(K-10)*95;
                const V Point(2110+I*1680+J*38+Y*.24,Y,737+Y*Y*.00018+J*28);
                if(K>0) { Beam(Batches[Wire],Last,Point,3); }

                Last=Point;
            }
        }
    }
}

// Two-character projecting signs. The polylines are measured on a ten-unit writing grid.
void ALQOldStreet::TextSign(FBatch* SignInk,FVector Origin,const FString& Caption,double Height,bool Vertical)
{
    using V=FVector;
    for(int I=0;I<Caption.Len();++I)
    {
        const double Offset=(I-(Caption.Len()-1)*.5)*Height*1.25;
        const V Center=Origin+V(0,Vertical?0:Offset,Vertical?-Offset:0);
        auto Pen=[&](std::initializer_list<int> Points)
        {
            bool First=true;
            V A=V::ZeroVector;
            for (int Code:Points)
            {
                const V B=Center+V(0,(Code/10-4.5)*Height*.1,(4.5-Code%10)*Height*.1);
                if (!First) { Beam(SignInk,A,B,Height*.088); }
                First=false;
                A=B;
            }
        };
        switch(Caption[I])
        {
        case TEXT('山'): Pen({4,8,98,94}); Pen({50,58});break;
        case TEXT('海'): Pen({1,12});Pen({4,15});Pen({9,27});Pen({40,23});Pen({32,92});Pen({44,37,97});Pen({44,84,79,69});Pen({25,95});Pen({54,65});Pen({56,67}); break;
        case TEXT('川'): Pen({11,16,9});Pen({42,47});Pen({81,89});break;
        case TEXT('白'): Pen({40,22});Pen({12,19}); Pen({12,82,89});Pen({15,85});Pen({18,88});break;
        case TEXT('水'): Pen({50,59,38});Pen({3,33,25,7});Pen({53,75,98});Pen({92,64});break;
        case TEXT('日'):case TEXT('田'):case TEXT('中'): Pen({12,17});Pen({12,82,87});Pen({17,87});
            if (Caption[I]!=TEXT('中')) { Pen({14,84}); }
            if (Caption[I]!=TEXT('日')) { Pen({Caption[I]==TEXT('中')?50:52,Caption[I]==TEXT('中')?59:57}); }break;
        case TEXT('明'): Pen({1,7,37,31,1});Pen({4,34});[[fallthrough]];
        case TEXT('月'):
        {
            const int L=Caption[I]==TEXT('月')?20:50;
            Pen({L+1,L+6,L-1});Pen({L+1,81,89,78});Pen({L+3,83});Pen({L+6,86});break;
        }
        case TEXT('春'):case TEXT('青'):
            Pen({11,81});Pen({22,72});Pen({4,94});
            if(Caption[I]==TEXT('春')) { Pen({50,34,6});Pen({64,96}); }
            else { Pen({50,54}); }
            Pen({25,29});Pen({25,75,79});Pen({27,77});Pen({29,79});break;
        case TEXT('光'):Pen({50,54});Pen({11,33});Pen({91,73});Pen({4,94});Pen({34,27,9});Pen({64,69,99,97});break;
        case TEXT('三'):Pen({11,81});Pen({24,74});Pen({8,98});break;
        case TEXT('木'):Pen({50,59});Pen({3,93});Pen({43,8});Pen({63,98});break;
        case TEXT('小'):Pen({50,59,38});Pen({23,6});Pen({73,96});break;
        case TEXT('云'):Pen({21,71});Pen({4,94});Pen({44,18,87});Pen({65,98});break;
        case TEXT('千'):Pen({80,12});Pen({50,59});Pen({4,94});break;
        case TEXT('叶'):Pen({2,7,37,32,2});Pen({60,69});Pen({43,93});break;
        case TEXT('花'):Pen({1,91});Pen({30,32});Pen({70,72});Pen({33,6});Pen({24,29});Pen({53,59,99,97});Pen({94,56});break;
        default: break;
        }
    }
}

void ALQOldStreet::LaneDetails()
{
    using namespace LQDistrict;
    using namespace LQCostume;
    auto* Van=Batch(0x23323a,.04);
    auto* Tin=Batch(0x667373,.042);
    auto* Parcel=Batch(0x876645,.065);
    auto* Paint=Batch(0x856140,.09);
    auto* Cover=Batch(0x202930,.05,false,2);
    auto* Bolt=Batch(0x4b5b60,.08,false,2);
    auto* Signal=Batch(0x81cacc,.76);
    FMesh M;
    const FFinish Rubber(0x141a20),Tube(0x557471,.58,.52),Seat(0x332522),Spokes(0x596064,.35,.56);
    for(double S:{-1.,1.})
    {
        for(int I=0;I<9;++I)
        {
            const double X=1240+I*949+(S>0?327:0);
            const V P(X,813*S,12);
            if(I%3==1)
            {
                // Handlebars, tubular frame, rims, spokes and saddle.
                auto L=[&](double A,double H){ return P+V(A,-S*48,H); };
                for(double K:{-58.,58.})
                {
                    const V Hub=L(K,34);
                    M.Cord(Rubber,2.9,[&](double T){return Hub+V(32*Cos(Circle*T),0,32*Sin(Circle*T));},28);
                    for(int N=0;N<12;++N) { M.Stroke(Spokes,Hub,Hub+V(31*Cos(N*Circle/12),0,31*Sin(N*Circle/12)),.43); }
                    M.Stroke(Tube,Hub,L(0,29),1.4);
                }
                M.Stroke(Tube,L(-58,34),L(-12,84),1.7);
                M.Stroke(Tube,L(-12,84),L(0,29),1.7);
                M.Stroke(Tube,L(-10,72),L(44,73),2);
                M.Stroke(Tube,L(44,73),L(0,29),2);
                M.Stroke(Tube,L(58,34),L(38,100),1.8);
                M.Stroke(Tube,L(38,100)+V(0,23,0),L(38,100)-V(0,23,0),1.4);
                M.Oval(Seat,L(-9,87),{15,8,4});
            }
            else if (I%2)
            {
                for(int J=0;J<3;++J)
                {
                    const V Q=P+V(J==2?32:61.*J,0,J==2?68:22);
                    Box(Parcel,Q,{59,45,44});
                    Box(Paint,Q,{12,46,46});
                    Box(Van,Q+V(11,-24*S,2),{16,1,7});
                }
            }
            else
            {
                Box(Van,P+V(0,0,62),{83,58,124});
                Box(Tin,P+V(0,0,128),{91,66,6});
                for (int N=0;N<8;++N) { Box(Batches[NightInk],P+V(0,-S*30,46.+6*N),{62,4,4}); }
                Box(Signal,P+V(-26,-S*30,108),{9,2,4});
            }
            Box(Batches[Iron],P+V(55,-S*102,47),{12,12,94});
            Box(Tin,P+V(55,-S*102,79),{14,14,6});
            if (I%2==0)
            {
                const V M0(X+264,410*S,1);
                Box(Cover,M0,{84,84,2});
                Box(Bolt,M0+V(0,0,1),{72,72,1});
                for(int N=-3;N<=3;++N) { Box(Van,M0+V(0,8*N,2),{54.-2*N*N,3,1}); }
            }
        }
        for(int J=0;J<3;++J)
        {
            const V A(100+3240*J,S*866,711+89*J);
            for(int N=0;N<2;++N)
            {
                M.Cord(Rubber,1.75,[&](double T)
                { return A+V(3270*T,-S*(25+N*13),-147*Sin(T*UE_DOUBLE_PI)-N*32); },24,5);
            }
        }
    }
    auto* Part=NewObject<UProceduralMeshComponent>(this);
    Scenery(Part);
    M.Flush(Part,Bark);
}
