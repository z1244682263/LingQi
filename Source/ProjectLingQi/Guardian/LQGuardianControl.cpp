#include "Guardian/LQGuardian.h"
#include "AI/LQRevenant.h"
#include "Audio/LQSoundBank.h"
#include "Characters/LQHero.h"
#include "Combat/LQCombatComponent.h"
#include "Core/LQPlayerController.h"
#include "Core/LQGameMode.h"
#include "World/LQOldStreet.h"
#include "Camera/CameraTypes.h"
#include "Components/PointLightComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"

ALQHero* ALQGuardian::Partner() const { return Hero.Get(); }

void ALQGuardian::CalcCamera(float Delta,FMinimalViewInfo& View)
{
    Super::CalcCamera(Delta,View);
    const auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
    if (!Mode || !Mode->InStreet() || GetActorLocation().X>=LQStreet::Landing) { return; }
    // The decorative awnings overhang the collision walls. Keep the lens over the lane.
    const double Spill=FMath::Abs(View.Location.Y)-610.;
    if (Spill<=0) { return; }
    const FVector Aim=View.Location+View.Rotation.Vector()*SpiritArm->TargetArmLength;
    View.Location.Y=FMath::Clamp(View.Location.Y,-610.,610.);
    View.Location.Z+=Spill*.91;
    View.Rotation=(Aim-View.Location).Rotation();
}

void ALQGuardian::SetProfile()
{
    Height=HeavySpirit()?MountainHeight:BaseHeight;
    SpiritArm->TargetOffset=FVector(0,0,Height*.51);
    SpiritArm->TargetArmLength=Height*1.58f;
    SpiritArm->SocketOffset=FVector(0,Height*.35,80);
    const FLinearColor Color=HeavySpirit()?FLinearColor(.008f,.47f,.85f):FLinearColor(.95f,.036f,.005f);
    if (Embers) { Embers->SetVectorParameterValue(TEXT("Dye"),Color); }
    Glow->SetLightColor(Color);
}

int ALQGuardian::Bond() const
{
    const auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
    if (!HeavySpirit()) { return BladeBond; }
    return Mode && Mode->InStreet()?Mode->MountainRank():MountainBond;
}

void ALQGuardian::Choose(int Slot)
{
    if (Slot<0 || Slot>=2 || Selected==Slot || !Hero.IsValid()) { return; }
    const auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
    if (Slot==1 && Mode && !Mode->MountainRank()) { Hint(TEXT("封印古槐后完成镇岳试炼")); return; }
    if (Fusion>0 || Windup>0 || SwapWait>0 || State==ELQPresence::Weapon || Exchange>0)
    { Hint(TEXT("当前动作结束后再切灵")); return; }
    if (Lives[Slot]<=0) { Hint(TEXT("灵体破碎    本场不可用")); return; }
    const int Previous=Selected;
    Selected=Slot;
    SetProfile();
    FVector Floor;
    if (State==ELQPresence::Manifest && !Fits(GetActorLocation(),Floor))
    {
        Selected=Previous;
        SetProfile();
        Hint(TEXT("空间不足    无法切灵"));
        return;
    }
    SwapWait=.85f;
    Ward=0;
    ChainTime=0;
    if (Summoned()) { ULQSoundBank::Emit(this,ELQCue::Summon,HeavySpirit()?.71f:1.f); }
    Hint(HeavySpirit()?TEXT("镇岳    震击 · 护主"):TEXT("玄戟    连斩 · 追击"));
}

void ALQGuardian::ReturnControl()
{
    if (auto* PC=Cast<ALQPlayerController>(GetController()); PC && Hero.IsValid())
    {
        if (!PC->HandOver(Hero.Get(),Handover)) { return; }
        Hero->Stats()->Guard(false);
        AutoWait=FMath::Max(AutoWait,.4f);
        Exchange=Handover;
        Repath=0;
    }
    bRunning=bBrace=false;
    Orders=FVector2D::ZeroVector;
}

void ALQGuardian::ToggleControl()
{
    if (Exchange>0 || !Hero.IsValid()) { return; }
    if (Driven()) { ReturnControl(); return; }
    if (State!=ELQPresence::Manifest) { Hint(TEXT("等守护灵完全显形后按 Z")); return; }
    if (auto* PC=Cast<ALQPlayerController>(Hero->GetController()); PC && PC->HandOver(this,Handover))
    {
        Hero->Stats()->Guard(false);
        Exchange=Handover;
        AssistWait=.3f;
        NoticeTime=0;
    }
}

void ALQGuardian::Pilot(FVector2D Axes,bool Run,bool Guard,bool Light,bool Heavy)
{
    Orders=Axes.GetClampedToMaxSize(1.);
    bRunning=Run;
    bBrace=Guard && Windup<=0;
    if ((!Light && !Heavy) || bBrace || Windup>0 || RecoveryLeft>0 || PilotWait>0) { return; }
    AActor* Enemy=Target();
    if (!CanReach(Enemy,GetActorLocation()+FVector(0,0,110),Reach+40)) { Enemy=nullptr; }
    if (Heavy && !Hero->Stats()->UseSpirit(7)) { Hint(TEXT("重击需要 7 灵力")); return; }
    Swing(Enemy,Heavy);
    bManual=true;
    PilotWait=Heavy?1.03f:HeavySpirit()?.83f:.58f;
    if (HeavySpirit() && Heavy) { Ward=2.4f; }
}

void ALQGuardian::PilotStep(float Delta,float& Movement)
{
    const FRotator Yaw(0,GetControlRotation().Yaw,0);
    const FVector Direction=Yaw.Vector()*Orders.Y+FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y)*Orders.X;
    const FVector Here=GetActorLocation();
    const auto* Enemy=Victim.Get();
    const double Facing=Enemy?(Enemy->GetActorLocation()-Here).Rotation().Yaw:Yaw.Yaw;
    SetActorRotation(FMath::RInterpTo(GetActorRotation(),FRotator(0,Facing,0),Delta,10));
    if (Windup>0 || Direction.IsNearlyZero()) { return; }
    const float Speed=PilotSpeed*(HeavySpirit()?.82f:1.f)*(bBrace?.43f:bRunning?1.45f:1.f);
    const FVector Next=Here+Direction*Speed*Delta;
    const FVector Center(0,0,Height*.5+18);
    FCollisionQueryParams Query(SCENE_QUERY_STAT(SpiritDrive),false,Hero.Get());
    FVector Ground;
    if (FVector::Dist2D(Hero->GetActorLocation(),Next)>900 || !Fits(Next,Ground) ||
        GetWorld()->SweepTestByObjectType(Here+Center,Ground+Center,FQuat::Identity,
            FCollisionObjectQueryParams(ECC_WorldStatic),FCollisionShape::MakeBox(FVector(Clearance,Clearance,Height*.5+8)),Query))
    {
        if (NoticeTime<=0) { Hint(TEXT("通行受限    Z 切回主角")); }
        return;
    }
    SetActorLocation(Ground);
    Movement=Speed/PilotSpeed;
}

void ALQGuardian::Assist(float Delta)
{
    ALQHero* Human=Hero.Get();
    if (!Human || Human->IsDodging() || Human->Stats()->IsAttacking()) { return; }
    AActor* Enemy=Target();
    const FVector Here=Human->GetActorLocation();
    const bool Fight=CanReach(Enemy,Here,650) && FVector::Dist2D(GetActorLocation(),Here)<740;
    const FVector GoalPos=Fight?Enemy->GetActorLocation():GetActorLocation();
    const FVector Dir=(GoalPos-Here).GetSafeNormal2D();
    const double Range=FVector::Dist2D(GoalPos,Here);
    Human->SetActorRotation(FMath::RInterpTo(Human->GetActorRotation(),Dir.Rotation(),Delta,14));
    if (Range>(Fight?125.:356.))
    {
        Human->GetCharacterMovement()->MaxWalkSpeed=Fight?420.f:555.f;
        Human->AddMovementInput(Dir,1,true);
    }
    else if (Fight && AssistWait<=0)
    {
        Human->SetActorRotation(Dir.Rotation());
        Human->Attack(false);
        AssistWait=1.08f;
    }
}

void ALQGuardian::OnPlayerHit(AActor* Other)
{
    if (!Hero.IsValid() || !Other) { return; }
    if (Fusion<=0 && (Summoned() || Other->IsA<ALQRevenant>())) { Hero->Stats()->AddResonance(14); }
    if (State!=ELQPresence::Manifest || Bond()<2 || Driven() || LinkWait>0 || (Windup>0 && (bOrder || bManual)) ||
        Other!=Target() || !CanReach(Other,GetActorLocation()+FVector(0,0,110),Reach)) { return; }
    if (Windup<=0) { Swing(Other,false); }
    else if (Victim.Get()!=Other) { return; }
    bSync=true;
    LinkWait=HeavySpirit()?3.3f:1.9f;
    Hint(HeavySpirit()?TEXT("镇岳    同步震击"):TEXT("玄戟    同步追击"));
}

void ALQGuardian::JointStrike()
{
    if (!Hero.IsValid() || Bond()<4) { Hint(TEXT("合击需要羁绊 4 级")); return; }
    auto* Enemy=Target();
    auto* Stats=Hero->Stats();
    if (State!=ELQPresence::Manifest || !CanReach(Enemy,Hero->GetActorLocation(),210) ||
        !CanReach(Enemy,GetActorLocation()+FVector(0,0,110),Reach))
    { Hint(TEXT("召唤后与主角一起靠近目标")); return; }
    if (Stats->Resonance()<PairCost) { Hint(TEXT("合击共鸣不足")); return; }
    if (Windup>0 || Hero->IsDodging() || Stats->IsAttacking() || Stats->IsGuarding())
    { Hint(TEXT("动作结束后再合击")); return; }
    Hero->SetActorRotation((Enemy->GetActorLocation()-Hero->GetActorLocation()).GetSafeNormal2D().Rotation());
    Hero->Attack(true);
    if (!Stats->IsAttacking()) { Hint(TEXT("主角需站稳并保留体力")); return; }
    Stats->AddResonance(-PairCost);
    Swing(Enemy,true);
    bPair=true;
    Windup=WindupTotal=.32f;
    Ward=HeavySpirit()?4.f:1.f;
    Hint(HeavySpirit()?TEXT("合击    山河震"):TEXT("合击    双曜斩"));
}

float ALQGuardian::Intercept(float Incoming)
{
    if (Fusion>0) { return Incoming*(HeavySpirit()?.38f:.8f); }
    if (State!=ELQPresence::Manifest || !Hero.IsValid() || FVector::Dist2D(Hero->GetActorLocation(),GetActorLocation())>740)
    { return Incoming; }
    const float Share=bBrace?.92f:Ward>0?.82f:Driven()?.65f:HeavySpirit()?.42f:0.f;
    float& Health=Lives[Selected];
    const float Taken=FMath::Min(Health,Incoming*Share);
    Health-=Taken;
    if (Health<=0) { Dismiss(); Hint(TEXT("灵体破碎    请切换守护灵")); }
    else if (Taken>0) { Hero->Stats()->AddResonance(bBrace?9:4); }
    return Incoming-Taken;
}

bool ALQGuardian::SavePartner(AActor* Source)
{
    auto* Boss=Cast<ALQRevenant>(Source);
    if (!Boss || (Boss->Style()!=ELQEnemyStyle::Serpent && Boss->Style()!=ELQEnemyStyle::Warlord) || bRescued || Bond()<3 || State!=ELQPresence::Manifest ||
        !Hero.IsValid() || !Hero->Stats()->UseSpirit(RescueCost)) { return false; }
    bRescued=true;
    Ward=1.8f;
    SaveTime=.22f;
    PriorDilation=UGameplayStatics::GetGlobalTimeDilation(this);
    UGameplayStatics::SetGlobalTimeDilation(this,.3f*PriorDilation);
    Boss->StaggerFor(1.2f);
    const FVector Push=(Boss->GetActorLocation()-Hero->GetActorLocation()).GetSafeNormal2D();
    Boss->LaunchCharacter(Push*380+FVector(0,0,165),true,true);
    ULQSoundBank::Emit(this,ELQCue::BreakGround,.68f);
    Hint(TEXT("极限救主    恢复 35% 生命"));
    UE_LOG(LogTemp,Display,TEXT("LQ_BOND rescue"));
    return true;
}

void ALQGuardian::CleanupSlowdown()
{
    if (SaveTime>0) { UGameplayStatics::SetGlobalTimeDilation(this,PriorDilation); SaveTime=0; }
}

void ALQGuardian::Fuse()
{
    if (!Hero.IsValid() || Fusion>0 || State==ELQPresence::Weapon || Vitality()<=0) { return; }
    auto* Stats=Hero->Stats();
    if (Bond()<5 || Stats->Resonance()<Stats->ResonanceLimit())
    { Hint(TEXT("融合需要满共鸣和羁绊 5 级")); return; }
    if (Windup>0 && bPair) { return; }
    Dismiss();
    if (!Body) { MakeVisual(); SetProfile(); }
    Stats->AddResonance(-Stats->ResonanceLimit());
    Fusion=FusionSeconds;
    Body->SetVisibility(false,true);
    Apparition->SetVisibility(false,true);
    Glyph->SetVisibility(true,true);
    Sparks->SetVisibility(true,true);
    SetActorHiddenInGame(false);
    SetActorTickEnabled(true);
    NoticeTime=0;
    FusionStep(0);
    ULQSoundBank::Emit(this,ELQCue::Summon,.64f);
    UE_LOG(LogTemp,Display,TEXT("LQ_BOND fusion start"));
}

void ALQGuardian::FusionStep(float Delta)
{
    Fusion=FMath::Max(0.f,Fusion-Delta);
    if (Fusion<=0) { Dismiss(); Hint(TEXT("融合结束")); return; }
    SetActorLocation(Hero->GetActorLocation()-FVector(0,0,90));
    Glyph->SetRelativeScale3D(FVector(.42,.42,1));
    Glyph->SetRelativeRotation(FRotator(0,Time*96,0));
    Sparks->SetRelativeScale3D(FVector(.32,.32,.35));
    Sparks->SetRelativeRotation(FRotator(0,Time*146,0));
    Glow->SetRelativeLocation(FVector(0,0,102));
    Glow->SetIntensity(1600+500*FMath::Sin(7*Time));
}
