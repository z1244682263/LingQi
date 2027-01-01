#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LQOldStreet.generated.h"

class UInstancedStaticMeshComponent;
class UStaticMesh;
class UMaterialInterface;

namespace LQStreet
{
constexpr int Top=1600, StairX=9400, Steps=80, Tread=40, Rise=20;
constexpr int Landing=StairX+Steps*Tread, Tree=16500, Shrine=16040;
constexpr int GateX=846, SummitApproach=14100;
constexpr int Trigger[]={1420,5650,SummitApproach};
constexpr int Encounter[]={3450,6740,15300};
constexpr int Barrier[]={4830,8820,15660};
constexpr int Checkpoint[]={0,5130,12750};
}

UCLASS()
class PROJECTLINGQI_API ALQOldStreet : public AActor
{
    GENERATED_BODY()
public:
    ALQOldStreet();
    virtual void Tick(float Delta) override;
    virtual void PostRegisterAllComponents() override;
    bool Build();
    void SetGateOpening(float Amount);
    void SetProgress(int Cleared);
    void ShutBehind(int Zone);
private:
    using FBatch=UInstancedStaticMeshComponent;
    UPROPERTY() TObjectPtr<UStaticMesh> Cube;
    UPROPERTY() TObjectPtr<UStaticMesh> Ball;
    UPROPERTY() TObjectPtr<UStaticMesh> Cylinder;
    UPROPERTY() TObjectPtr<UMaterialInterface> Stone;
    UPROPERTY() TObjectPtr<UMaterialInterface> Sky;
    UPROPERTY() TObjectPtr<UMaterialInterface> Bark;
    UPROPERTY() TObjectPtr<UMaterialInterface> Asphalt;
    UPROPERTY() TObjectPtr<UMaterialInterface> Curtain;
    UPROPERTY() TObjectPtr<UMaterialInterface> Plaster;
    UPROPERTY(Transient) TObjectPtr<class UMaterialInstanceDynamic> GateVeil;
    float LastOpening=-1.f;
    FBatch* Facade(uint32 Hex);
    void Scenery(class UProceduralMeshComponent* Part);
    void TextSign(FBatch* SignInk,FVector Origin,const FString& Caption,double Height,bool Vertical=false);
    void Hillside();
    void LaneDetails();
    UPROPERTY(Transient) TArray<TObjectPtr<UInstancedStaticMeshComponent>> Batches;
    UPROPERTY(Transient) TArray<TObjectPtr<UInstancedStaticMeshComponent>> Wards;
    UPROPERTY(Transient) TArray<TObjectPtr<UInstancedStaticMeshComponent>> WardEdges;
    UPROPERTY(Transient) TObjectPtr<UInstancedStaticMeshComponent> Rear;
    UPROPERTY(Transient) TObjectPtr<UInstancedStaticMeshComponent> SealTrace;
    FRandomStream Dice{1776};
    FBatch* Batch(uint32 Hex,float Light=0,bool bSolid=false,int Shape=0,bool bRoad=false);
    void Box(FBatch* Group,FVector Center,FVector Size,FRotator Rot=FRotator::ZeroRotator);
    void Beam(FBatch* Group,FVector A,FVector B,double Width,double Depth=0);
    void LightAt(FVector Site,FLinearColor Color,float Intensity,float Range);
    void Lantern(FVector Point,double Scale,bool bLit);
    void Road();
    void Buildings();
    UPROPERTY() TObjectPtr<UMaterialInterface> Grain;
    UPROPERTY() TObjectPtr<UMaterialInterface> Furrow;
    UPROPERTY() TObjectPtr<UMaterialInterface> Weather;
    void Relief(int Start,FVector Pivot,double Size,FBatch* Palette);
    void Vows(FVector Base);
    UPROPERTY() TObjectPtr<class UNiagaraSystem> Motes;
    void Gate();
    void Summit();
    bool Heritage(const FString& Name,FVector Base,UMaterialInterface* Finish);
    void BuildTree();
    void Skyline();
};
