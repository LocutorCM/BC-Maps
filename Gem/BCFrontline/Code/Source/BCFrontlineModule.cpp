/*
 * BC Frontline gameplay module.
 * Copyright (c) 2026 LocutorCM. All rights reserved.
 */
#include <AzCore/Memory/SystemAllocator.h>
#include <AzCore/Module/Module.h>
#include <BCFrontline/BCFrontlinePlayerComponent.h>
#include <BCFrontline/BCFrontlineTargetComponent.h>
#include <BCFrontline/BCFrontlineEnemyComponent.h>

namespace BCFrontline
{
    class BCFrontlineModule final : public AZ::Module
    {
    public:
        AZ_RTTI(BCFrontlineModule, "{A8C0F1E2-1A24-4A1B-9C3B-1C0A2A9D6101}", AZ::Module);
        AZ_CLASS_ALLOCATOR(BCFrontlineModule, AZ::SystemAllocator);

        BCFrontlineModule()
        {
            m_descriptors.insert(m_descriptors.end(), {
                BCFrontlinePlayerComponent::CreateDescriptor(),
                BCFrontlineTargetComponent::CreateDescriptor(),
                BCFrontlineEnemyComponent::CreateDescriptor()
            });
        }
    };
}

AZ_DECLARE_MODULE_CLASS(Gem_BCFrontline, BCFrontline::BCFrontlineModule)
