#include "VehicleEngineComponent.h"
#include "GameFramework/Actor.h"

UVehicleEngineComponent::UVehicleEngineComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    bWantsInitializeComponent = true;
}

void UVehicleEngineComponent::InitializeComponent()
{
    Super::InitializeComponent();

    if (GetOwner())
        FuelTank = GetOwner()->FindComponentByClass<UFuelTankComponent>();

    // Validate settings

    MinFuelRate = FMath::Max(0.0, MinFuelRate);
    MaxFuelRate = FMath::Max(MinFuelRate, MaxFuelRate);

    HeatingRate = FMath::Max(0.0, HeatingRate);
    CoolingRate = FMath::Max(0.0, CoolingRate);

    OverheatTemperature = FMath::Max(
        MinTemperature + 0.01, OverheatTemperature
    );

    RestartTemperature = FMath::Clamp(
        RestartTemperature,
        MinTemperature,
        OverheatTemperature - 0.01
    );

    Load = FMath::Clamp(InitialLoad, 0.0, 100.0);
    Temperature = MinTemperature;

    bRunning = false;
    bOverheated = false;
}

bool UVehicleEngineComponent::HasFuel() const
{
    return IsValid(FuelTank.Get()) && FuelTank->GetFuel() > 0.0;
}

void UVehicleEngineComponent::StartEngine()
{
    if (bRunning || bOverheated || !HasFuel())
        return;

    bRunning = true;
    OnEngineChanged.Broadcast();
}

void UVehicleEngineComponent::StopEngine()
{
    if (!bRunning)
        return;

    bRunning = false;
    OnEngineChanged.Broadcast();
}

void UVehicleEngineComponent::SetLoad(double NewLoad)
{
    if (!FMath::IsFinite(NewLoad))
        return;

    Load = FMath::Clamp(NewLoad, 0.0, 100.0);
    OnEngineChanged.Broadcast();
}

void UVehicleEngineComponent::TickComponent(
    float DeltaTime,
    ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    double OldTemperature = Temperature;
    bool OldRunning = bRunning;
    bool OldOverheated = bOverheated;

    double RemainingTime = DeltaTime;
    double FuelToConsume = 0.0;

    if (bRunning && HasFuel())
    {
        double Alpha = Load / 100.0;

        double FuelRate = FMath::Lerp(
            MinFuelRate, MaxFuelRate, Alpha
        );

        double Heat = HeatingRate * Alpha;
        double Fuel = FuelTank->GetFuel();

        double Step = DeltaTime;

        if (FuelRate > 0.0)
            Step = FMath::Min(Step, Fuel / FuelRate);

        if (Heat > 0.0)
            Step = FMath::Min(
                Step, (OverheatTemperature - Temperature) / Heat
            );

        FuelToConsume = FuelRate * Step;
        Temperature += Heat * Step;

        RemainingTime -= Step;

        // No fuel

        if (FuelRate > 0.0 && FuelToConsume >= Fuel - 0.000001)
        {
            FuelToConsume = Fuel;
            bRunning = false;
        }

        // Overheating

        if (Temperature >= OverheatTemperature - 0.000001)
        {
            Temperature = OverheatTemperature;
            bOverheated = true;
            bRunning = false;
        }
    }
    else
    {
        bRunning = false;
    }

    // Cooling

    if (!bRunning)
    {
        Temperature = FMath::Max(
            MinTemperature,
            Temperature - CoolingRate * RemainingTime
        );

        if (Temperature <= RestartTemperature)
            bOverheated = false;
    }

    if (FuelToConsume > 0.0)
        FuelTank->ConsumeFuel(FuelToConsume);

    // Notify UI

    if (OldTemperature != Temperature ||
        OldRunning != bRunning ||
        OldOverheated != bOverheated)
    {
        OnEngineChanged.Broadcast();
    }
}