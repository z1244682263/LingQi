#include "Core/LQPlayerController.h"

#include "Characters/LQHero.h"
#include "Core/LQGameMode.h"
#include "Guardian/LQGuardian.h"
#include "AI/LQRevenant.h"
#include "Combat/LQCombatComponent.h"
#include "World/LQTrainingDummy.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputCoreTypes.h"
#include "InputKeyEventArgs.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

void ALQPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    auto* Input = Cast<UEnhancedInputComponent>(InputComponent);
    if (!ensureMsgf(Input, TEXT("Check DefaultInput.ini: EnhancedInputComponent required"))) { return; }
    OnFoot = NewObject<UInputMappingContext>(this);

    auto Action = [this](EInputActionValueType Type)
    {
        auto* Item = NewObject<UInputAction>(OnFoot.Get());
        Item->ValueType = Type;
        return Item;
    };
    auto* Move = Action(EInputActionValueType::Axis2D);
    Move->AccumulationBehavior = EInputActionAccumulationBehavior::Cumulative;
    auto MapAxis = [this, Move](FName Name, bool bVertical, bool bNegative)
    {
        FEnhancedActionKeyMapping& Binding = OnFoot->MapKey(Move, FKey(Name));
        if (bNegative) { Binding.Modifiers.Add(NewObject<UInputModifierNegate>(OnFoot.Get())); }
        if (bVertical) { Binding.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(OnFoot.Get())); }
    };
    MapAxis(ForwardKey, true, false);
    MapAxis(BackKey, true, true);
    MapAxis(LeftKey, false, true);
    MapAxis(RightKey, false, false);
    auto* Look = Action(EInputActionValueType::Axis2D);
    OnFoot->MapKey(Look, EKeys::Mouse2D);
    auto* Run = Action(EInputActionValueType::Boolean);
    auto* Jump = Action(EInputActionValueType::Boolean);
    auto* Dodge = Action(EInputActionValueType::Boolean);
    OnFoot->MapKey(Run, FKey(RunKey));
    OnFoot->MapKey(Jump, FKey(JumpKey));
    OnFoot->MapKey(Dodge, FKey(DodgeKey));
    Input->BindAction(Move, ETriggerEvent::Triggered, this, &ThisClass::OnMove);
    Input->BindAction(Look, ETriggerEvent::Triggered, this, &ThisClass::OnLook);
    Input->BindAction(Run, ETriggerEvent::Triggered, this, &ThisClass::OnRun);
    Input->BindAction(Jump, ETriggerEvent::Started, this, &ThisClass::OnJumpPressed);
    Input->BindAction(Dodge, ETriggerEvent::Started, this, &ThisClass::OnDodgePressed);
    auto Button = [&](FName Key, void (ALQPlayerController::*Callback)())
    {
        auto* Item = Action(EInputActionValueType::Boolean);
        OnFoot->MapKey(Item,FKey(Key));
        Input->BindAction(Item,ETriggerEvent::Started,this,Callback);
    };
    Button(LightKey,&ThisClass::OnLight);
    Button(HeavyKey,&ThisClass::OnHeavy);
    Button(LockKey,&ThisClass::OnLock);
    Button(NextKey,&ThisClass::OnNext);
    Button(PreviousKey,&ThisClass::OnPrevious);
    Button(InteractKey,&ThisClass::OnInteract);
    Button(ControlKey,&ThisClass::OnSwitch);
    Button(FirstKey,&ThisClass::OnFirst);
    Button(SecondKey,&ThisClass::OnSecond);
    Button(PairKey,&ThisClass::OnPair);
    Button(FusionKey,&ThisClass::OnFuse);
    Button(SummonKey,&ThisClass::OnSummon);
    Button(OrderKey,&ThisClass::OnOrder);
    Button(DuelKey,&ThisClass::OnDuel);
    Button(RangedKey,&ThisClass::OnRanged);
    Button(ArmoredKey,&ThisClass::OnArmored);
    auto* Guard = Action(EInputActionValueType::Boolean);
    OnFoot->MapKey(Guard,FKey(GuardKey));
    Input->BindAction(Guard,ETriggerEvent::Triggered,this,&ThisClass::OnGuard);
}

void ALQPlayerController::BeginPlay()
{
    Super::BeginPlay();
    if (!IsLocalController()) { return; }
    if (auto* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
    {
        if (OnFoot) { Subsystem->AddMappingContext(OnFoot, 0); }
    }
    SetInputMode(FInputModeGameOnly());
    bShowMouseCursor = false;
    InitMenu();
    if (PlayerCameraManager)
    {
        PlayerCameraManager->ViewPitchMin = -65.f;
        PlayerCameraManager->ViewPitchMax = 48.f;
    }
    auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
    SetControlRotation(FRotator(Mode && Mode->InStreet()?8.f:-12.f,GetControlRotation().Yaw,0.f));
}

void ALQPlayerController::EndPlay(const EEndPlayReason::Type Reason)
{
    if (OnFoot && GetLocalPlayer())
    {
        if (auto* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
        {
            Subsystem->RemoveMappingContext(OnFoot);
        }
    }
    Super::EndPlay(Reason);
}

void ALQPlayerController::OnMove(const FInputActionValue& Input)
{
    Axes = Input.Get<FVector2D>();
}

ALQHero* ALQPlayerController::MainHero() const
{
    if (auto* Spirit=Cast<ALQGuardian>(GetPawn())) { return Spirit->Partner(); }
    return Cast<ALQHero>(GetPawn());
}

bool ALQPlayerController::HandOver(APawn* Next,float Duration)
{
    APawn* Previous=GetPawn();
    if (!Previous || !IsValid(Next) || Next==Previous || !HasAuthority()) { return false; }
    const FRotator Rotation=GetControlRotation();
    const bool AutoView=bAutoManageActiveCameraTarget;
    bAutoManageActiveCameraTarget=false;
    Possess(Next);
    if (GetPawn()!=Next)
    {
        Possess(Previous);
        bAutoManageActiveCameraTarget=AutoView;
        return false;
    }
    SetControlRotation(FRotator(Next->IsA<ALQGuardian>()?-17.f:-10.f,Rotation.Yaw,0));
    SetViewTargetWithBlend(Next,Duration,VTBlend_Cubic,0.f,true);
    bAutoManageActiveCameraTarget=AutoView;
    UE_LOG(LogTemp,Display,TEXT("LQ_BOND control=%s"),*Next->GetClass()->GetName());
    return true;
}

void ALQPlayerController::OnLook(const FInputActionValue& Input)
{
    if (const auto* Hero = MainHero(); Hero && Hero->FocusTarget()) { return; }
    const FVector2D Mouse = Input.Get<FVector2D>();
    AddYawInput(Mouse.X * LookSensitivity);
    // FSceneViewport already converts upward cursor movement to positive MouseY.
    AddPitchInput((bInvertPitch ? -Mouse.Y : Mouse.Y) * LookSensitivity);
}

void ALQPlayerController::UpdateAim(ALQHero& Hero, float Delta)
{
    if (auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>(); Mode && Mode->Opponent())
    {
        ALQRevenant* Enemy=Mode->Opponent();
        if (bToggle) { Hero.SetTarget(Hero.FocusTarget() ? nullptr : Enemy); }
        if (Hero.FocusTarget() && Mode->State()==ELQDuel::Active)
        {
            const double Yaw=(Enemy->GetActorLocation()-GetPawn()->GetActorLocation()).Rotation().Yaw;
            SetControlRotation(FMath::RInterpTo(GetControlRotation(),FRotator(GetPawn()!=&Hero?-18.f:Mode->InStreet()?-9.f:-18.f,Yaw,0),Delta,12.f));
        }
        return;
    }
    auto* Current = Cast<ALQTrainingDummy>(Hero.FocusTarget());
    if (!bToggle && !bInteract && !Current) { return; }
    auto Visible = [&](ALQTrainingDummy* Dummy)
    {
        if (Dummy->Stats()->Health()<=0 || Hero.GetDistanceTo(Dummy)>LockRange) { return false; }
        FCollisionQueryParams Query(SCENE_QUERY_STAT(LingQiFocus),false,&Hero);
        Query.AddIgnoredActor(Dummy);
        return !GetWorld()->LineTraceTestByChannel(Hero.GetActorLocation(),Dummy->GetActorLocation(),ECC_Visibility,Query);
    };
    if (Current && !Visible(Current)) { Current = nullptr; }
    if (bToggle && Current) { Current = nullptr; }
    else if (bToggle || (Cycle && Current) || bInteract)
    {
        TArray<ALQTrainingDummy*> Options;
        for (TActorIterator<ALQTrainingDummy> It(GetWorld()); It; ++It)
        {
            if (Visible(*It)) { Options.Add(*It); }
        }
        Options.Sort([&](const ALQTrainingDummy& A,const ALQTrainingDummy& B)
        {
            return (A.GetActorLocation()-Hero.GetActorLocation()).Rotation().Yaw <
                   (B.GetActorLocation()-Hero.GetActorLocation()).Rotation().Yaw;
        });
        if (Current && Cycle && Options.Num())
        {
            Current = Options[(Options.IndexOfByKey(Current)+Cycle+Options.Num())%Options.Num()];
        }
        ALQTrainingDummy* Best = nullptr;
        double Score = -1.e9;
        for (auto* Dummy : Options)
        {
            const FVector Dir = Dummy->GetActorLocation()-Hero.GetActorLocation();
            const double Dot = FVector::DotProduct(Dir.GetSafeNormal2D(),GetControlRotation().Vector().GetSafeNormal2D());
            const double Candidate = Dot - Dir.Size2D()/LockRange;
            if (Candidate>Score && (Dot>0 || bInteract))
            { Best=Dummy; Score=Candidate; }
        }
        if (bToggle) { Current=Best; }
        if (bInteract)
        {
            if (auto* Partner = Current ? Current : Best) { Partner->Challenge(&Hero); }
        }
    }
    Hero.SetTarget(Current);
    if (Current)
    {
        const double Yaw = (Current->GetActorLocation()-Hero.GetActorLocation()).Rotation().Yaw;
        SetControlRotation(FMath::RInterpTo(GetControlRotation(),FRotator(-18,Yaw,0),Delta,12.f));
    }
}

#if !UE_BUILD_SHIPPING
void ALQPlayerController::ProcessPlayerInput(const float DeltaTime, const bool bGamePaused)
{
    static const bool bCombatSmoke = FParse::Param(FCommandLine::Get(),TEXT("LingQiCombat"));
    static const bool bDuelSmoke = FParse::Param(FCommandLine::Get(),TEXT("LingQiDuel"));
    static const bool bLevelSmoke=FParse::Param(FCommandLine::Get(),TEXT("LingQiLevel"));
    static const bool bGuardianSmoke=FParse::Param(FCommandLine::Get(),TEXT("LingQiGuardian"));
    static const bool bBondSmoke=FParse::Param(FCommandLine::Get(),TEXT("LingQiBond"));
    static const bool bTrialSmoke=FParse::Param(FCommandLine::Get(),TEXT("LingQiTrial"));
    static const bool bMenuSmoke=FParse::Param(FCommandLine::Get(),TEXT("LingQiMenu"));
    if (bMenuSmoke && IsLocalController()) { MenuSmoke.Step(*this); }
    if (bTrialSmoke && IsLocalController())
    {
        TrialSmoke.Step(*this,{ForwardKey,RunKey,LightKey,HeavyKey,InteractKey,DuelKey,SecondKey,SummonKey,DodgeKey,FusionKey});
    }
    if (bBondSmoke && IsLocalController())
    {
        BondSmoke.Step(*this,{ForwardKey,RunKey,LightKey,HeavyKey,InteractKey,GuardKey,SummonKey,OrderKey,
            ControlKey,FirstKey,SecondKey,PairKey,FusionKey});
    }
    if (bGuardianSmoke && IsLocalController())
    {
        GuardianSmoke.Step(*this,{ForwardKey,RunKey,LightKey,HeavyKey,InteractKey,GuardKey,SummonKey,OrderKey});
    }
    if (bLevelSmoke && IsLocalController())
    {
        LevelSmoke.Step(*this,{ForwardKey,RunKey,LightKey,HeavyKey,InteractKey,BackKey,DodgeKey});
    }
    if (bDuelSmoke && IsLocalController())
    {
        DuelSmoke.Step(*this,{DuelKey,LightKey,HeavyKey,ArmoredKey,RangedKey,ForwardKey});
    }
    if (bCombatSmoke && IsLocalController())
    {
        CombatSmoke.Step(*this, {ForwardKey,LightKey,HeavyKey,LockKey,NextKey,PreviousKey,InteractKey,GuardKey,DodgeKey});
    }
    if (Smoke.UsingBindings())
    {
        Smoke.Inject(*this, {ForwardKey, BackKey, LeftKey, RightKey, RunKey, JumpKey, DodgeKey});
    }
    if (FParse::Param(FCommandLine::Get(),TEXT("CheckExplore")) && IsLocalController() && GetPawn())
    {
        static int Count=0;
        static bool Passed=true;
        ++Count;
        auto Key=[&](FKey K,int First,int Last)
        {
            if (Count!=First && Count!=Last) { return; }
            InputKey(FInputKeyEventArgs::CreateSimulated(K,Count==First?IE_Pressed:IE_Released,Count==First?1.f:0.f));
        };
        static double LastPitch=0;
        if (Count==4 || Count==8 || Count==12 || Count==16 || Count==20)
        {
            const double Pitch=GetViewTarget()->GetActorRotation().Pitch;
            if (Count!=4)
            {
                const double Change=FMath::UnwindDegrees(Pitch-LastPitch);
                Passed&=(Count==8 || Count==20) ? Change>.01 : Change<-.01;
                UE_LOG(LogTemp,Display,TEXT("LQ_EXPLORE invert=%d deltaPitch=%.3f"),bInvertPitch,Change);
            }
            LastPitch=Pitch;
            bInvertPitch=Count==12 || Count==16;
            if (Count<20)
            {
                InputKey(FInputKeyEventArgs::CreateSimulated(EKeys::MouseY,IE_Axis,Count==4 || Count==12?40.f:-40.f,1));
            }
        }
        Key(EKeys::W,8,75); Key(EKeys::LeftShift,13,70);
        Key(EKeys::SpaceBar,17,20); Key(EKeys::F,44,46); Key(EKeys::SpaceBar,49,67);
        Key(EKeys::C,81,83); Key(EKeys::Escape,98,100);
        if(Count==22 || Count==71 || Count==89 || Count==108)
        {
            const FVector P=GetPawn()->GetActorLocation();
            const FVector Eye=GetViewTarget()->GetActorLocation();
            const bool Good=Count==22?P.Z>129:Count==71?P.X>1000 && P.Z>215:
                Count==89?Eye.Z>608 && Eye.X<410:FVector::Dist(Eye,P)<110;
            Passed&=Good;
            UE_LOG(LogTemp,Display,TEXT("LQ_EXPLORE frame=%d pawn=%s camera=%s ok=%d"),Count,*P.ToString(),*Eye.ToString(),Good);
            if(Count==108)
            {
                UE_LOG(LogTemp,Display,TEXT("LQ_EXPLORE %s"),Passed?TEXT("PASS"):TEXT("FAIL"));
                FPlatformMisc::RequestExitWithStatus(false,Passed?0:1,TEXT("Explore check"));
            }
        }
    }
    Super::ProcessPlayerInput(DeltaTime, bGamePaused);
}
#endif

void ALQPlayerController::PostProcessInput(const float DeltaTime, const bool bGamePaused)
{
    Super::PostProcessInput(DeltaTime, bGamePaused);
#if !UE_BUILD_SHIPPING
    static const bool bSmoke = FParse::Param(FCommandLine::Get(), TEXT("LingQiSmoke"));
    if (bSmoke && IsLocalController())
    {
        auto* System = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
        Smoke.Advance(DeltaTime, *this, Cast<ALQHero>(GetPawn()),
            System && OnFoot && System->HasMappingContext(OnFoot));
        if (!Smoke.UsingBindings()) { return; }
    }
#endif
    // 同帧先合并方向，再做动作仲裁，避免按键绑定顺序改变闪避方向。
    if (FParse::Param(FCommandLine::Get(),TEXT("LingQiTour")))
    {
        if (auto* Hero=MainHero())
        {
            Hero->Drive(Axes,IsInputKeyDown(EKeys::LeftShift),WasInputKeyJustPressed(EKeys::SpaceBar),false);
            if (Hero->GetCharacterMovement()->IsFlying())
            {
                Hero->AddMovementInput(FVector::UpVector,Axes.Y*GetControlRotation().Vector().Z+
                    IsInputKeyDown(EKeys::SpaceBar)-IsInputKeyDown(EKeys::LeftControl));
            }
        }
        Axes=FVector2D::ZeroVector;
        return;
    }
    if (bTitlePending && MainHero())
    {
        bTitlePending=false;
        ApplyPreferences(false);
        OpenPanel(ELQPanel::Title);
    }
    if (Panel==ELQPanel::Closed && !bGamePaused && !IsMoveInputIgnored())
    {
        if (auto* Hero = MainHero())
        {
            auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
            if (bInteract && Mode && Mode->InStreet()) { Mode->Seal(Hero); bInteract=false; }
            if (bDuel && Mode) { Mode->BeginDuel(Hero,ELQEnemyStyle::Blade); }
            if (bRanged && Mode) { Mode->BeginDuel(Hero,ELQEnemyStyle::Ranged); }
            if (bArmored && Mode) { Mode->BeginDuel(Hero,ELQEnemyStyle::Armored); }
            if (!Mode || (!Mode->Finished() && (Mode->State()==ELQDuel::Training || Mode->State()==ELQDuel::Active)))
            {
                UpdateAim(*Hero,DeltaTime);
                if (Hero->Ally() && Hero->Stats()->Health()>0)
                {
                    auto* Spirit=Hero->Ally();
                    if (Slot>=0) { Spirit->Choose(Slot); }
                    if (bSwitch) { Spirit->ToggleControl(); }
                    else if (bFuse) { Spirit->Fuse(); }
                    else if (bPair) { Spirit->JointStrike(); }
                    else if (bSummon) { Hero->Ally()->Toggle(); }
                    else if (bOrder) { Hero->Ally()->Command(); }
                }
                if (auto* Spirit=Cast<ALQGuardian>(GetPawn()))
                { Spirit->Pilot(Axes,bRunHeld,bGuardHeld,bLightEdge,bHeavyEdge); }
                else
                {
                    Hero->Stats()->Guard(bGuardHeld && !Hero->IsDodging() && Hero->GetCharacterMovement()->IsMovingOnGround());
                    if ((bLightEdge || bHeavyEdge) && !bDodgeEdge && !bGuardHeld) { Hero->Attack(bHeavyEdge); }
                    Hero->Drive(Axes, bRunHeld, bJumpEdge, bDodgeEdge);
                }
            }
        }
    }
    Axes = FVector2D::ZeroVector;
    bRunHeld = bJumpEdge = bDodgeEdge = false;
    bLightEdge = bHeavyEdge = false;
    bGuardHeld = bToggle = bInteract = false;
    Slot=-1;
    bSwitch=bPair=bFuse=false;
    bSummon = bOrder = false;
    bDuel = bRanged = bArmored = false;
    Cycle = 0;
}
