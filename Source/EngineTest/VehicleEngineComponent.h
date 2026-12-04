#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FuelTankComponent.h"
#include "VehicleEngineComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEngineChanged);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ENGINETEST_API UVehicleEngineComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UVehicleEngineComponent();

    // Settings

    UPROPERTY(EditAnywhere, Category = "Engine")
    double InitialLoad = 0.0;

    UPROPERTY(EditAnywhere, Category = "Engine")
    double MinFuelRate = 0.2;

    UPROPERTY(EditAnywhere, Category = "Engine")
    double MaxFuelRate = 1.0;

    UPROPERTY(EditAnywhere, Category = "Engine")
    double MinTemperature = 20.0;

    UPROPERTY(EditAnywhere, Category = "Engine")
    double HeatingRate = 10.0;

    UPROPERTY(EditAnywhere, Category = "Engine")
    double CoolingRate = 5.0;

    UPROPERTY(EditAnywhere, Category = "Engine")
    double OverheatTemperature = 100.0;

    UPROPERTY(EditAnywhere, Category = "Engine")
    double RestartTemperature = 80.0;

    // State

    UPROPERTY(BlueprintReadOnly, Category = "Engine")
    double Load = 0.0;

    UPROPERTY(BlueprintReadOnly, Category = "Engine")
    double Temperature = 20.0;

    UPROPERTY(BlueprintReadOnly, Category = "Engine")
    bool bRunning = false;

    UPROPERTY(BlueprintReadOnly, Category = "Engine")
    bool bOverheated = false;

    UPROPERTY(BlueprintReadOnly, Transient, Category = "Engine")
    TObjectPtr<UFuelTankComponent> FuelTank = nullptr;

    UPROPERTY(BlueprintAssignable, Category = "Engine")
    FOnEngineChanged OnEngineChanged;

    // Methods

    UFUNCTION(BlueprintCallable, Category = "Engine")
    void StartEngine();

    UFUNCTION(BlueprintCallable, Category = "Engine")
    void StopEngine();

    UFUNCTION(BlueprintCallable, Category = "Engine")
    void SetLoad(double NewLoad);

    UFUNCTION(BlueprintPure, Category = "Engine")
    bool HasFuel() const;

protected:
    virtual void InitializeComponent() override;

    virtual void TickComponent(
        float DeltaTime,
        ELevelTick TickType,
        FActorComponentTickFunction* ThisTickFunction
    ) override;
};