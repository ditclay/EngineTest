#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FuelTankComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFuelChanged);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ENGINETEST_API UFuelTankComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFuelTankComponent();

    UPROPERTY(EditAnywhere, Category = "Fuel")
    double InitialFuel = 10.0;

    UPROPERTY(BlueprintAssignable, Category = "Fuel")
    FOnFuelChanged OnFuelChanged;

    UFUNCTION(BlueprintPure, Category = "Fuel")
    double GetFuel() const { return Fuel; }

    void ConsumeFuel(double Amount);

protected:
    virtual void InitializeComponent() override;

private:
    double Fuel = 0.0;
};