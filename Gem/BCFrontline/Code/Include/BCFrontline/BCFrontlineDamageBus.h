/*
 * BC Frontline local damage event bus.
 * Copyright (c) 2026 LocutorCM. All rights reserved.
 */
#pragma once

#include <AzCore/EBus/EBus.h>
#include <AzCore/Math/Vector3.h>
#include <AzCore/Component/EntityId.h>

namespace BCFrontline
{
    class DamageRequests : public AZ::EBusTraits
    {
    public:
        using BusIdType = AZ::EntityId;
        static constexpr AZ::EBusAddressPolicy AddressPolicy = AZ::EBusAddressPolicy::ById;
        static constexpr AZ::EBusHandlerPolicy HandlerPolicy = AZ::EBusHandlerPolicy::Single;
        virtual void ApplyDamage(float amount, const AZ::Vector3& impactPoint) = 0;
        virtual bool IsAlive() const = 0;
    };
    using DamageRequestBus = AZ::EBus<DamageRequests>;
}
