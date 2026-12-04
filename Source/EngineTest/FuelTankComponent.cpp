#include "FuelTankComponent.h"

UFuelTankComponent::UFuelTankComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    bWantsInitializeComponent = true;
}

void UFuelTankComponent::InitializeComponent()
{
    Super::InitializeComponent();

    Fuel = FMath::Max(0.0, InitialFuel);
}

void UFuelTankComponent::ConsumeFuel(double Amount)
{
    if (!FMath::IsFinite(Amount) || Amount <= 0.0 || Fuel <= 0.0)
        return;

    Fuel = FMath::Max(0.0, Fuel - Amount);

    OnFuelChanged.Broadcast();
}