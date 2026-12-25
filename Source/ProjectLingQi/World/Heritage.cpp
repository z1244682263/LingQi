#include "World/LQQuarter.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/MemoryReader.h"

bool ALQOldStreet::Heritage(const FString& Name,FVector Base,UMaterialInterface* Finish)
{
    TArray<uint8> Bytes;
    if(!FFileHelper::LoadFileToArray(Bytes,*(FPaths::ProjectContentDir()/TEXT("Heritage")/(Name+TEXT(".meshbin")))) || Bytes.Num()<8) {return false;}
    FMemoryReader Input(Bytes);
    int32 Count=0,Size=0;
    Input<<Count<<Size;
    if(Count<=0 || Size<=0 || Size%3 || Bytes.Num()!=8LL+36LL*Count+4LL*Size) {return false;}
    LQCostume::FMesh Mesh;
    for(int I=0;I<Count;++I)
    {
        float D[9];
        Input.Serialize(D,sizeof D);
        const FVector Normal=FVector(D[3],D[4],D[5]).GetSafeNormal();
        Mesh.Points.Add(Base+FVector(D[0],D[1],D[2]));
        Mesh.Normals.Add(Normal);
        Mesh.Tangents.Emplace(((FMath::Abs(Normal.Z)<.98?FVector::UpVector:FVector::RightVector)^Normal).GetSafeNormal(),false);
        Mesh.Colors.Add(FLinearColor(D[6],D[7],D[8]).ToFColor(false));
        Mesh.UV.Emplace((D[0]+D[1])*.01,D[2]*.01);
        Mesh.Surface.Emplace(.94,0.);
    }
    Mesh.Indices.SetNumUninitialized(Size);
    Input.Serialize(Mesh.Indices.GetData(),4LL*Size);
    for(int32 I:Mesh.Indices) {if(I<0 || I>=Count){return false;}}
    auto* Part=NewObject<UProceduralMeshComponent>(this);
    Scenery(Part);
    Mesh.Flush(Part,Finish);
    UE_LOG(LogTemp,Display,TEXT("HERITAGE %s triangles %d"),*Name,Size/3);
    return true;
}