/*
 * BC Frontline gameplay component.
 * Copyright (c) 2026 LocutorCM. All rights reserved.
 */
#pragma once

#include <AzCore/Component/Component.h>
#include <AzCore/Component/TickBus.h>
#include <AzCore/Math/Vector2.h>
#include <AzFramework/Input/Events/InputChannelEventListener.h>

namespace BCFrontline
{
    //! Attach to a runtime camera/player entity. Provides keyboard, mouse and
    //! two-thumb touch movement/look plus a small local weapon-state prototype.
    class BCFrontlinePlayerComponent
        : public AZ::Component
        , private AZ::TickBus::Handler
        , private AzFramework::InputChannelEventListener
    {
    public:
        AZ_COMPONENT(BCFrontlinePlayerComponent, "{B9E9C1D7-3F5A-4B28-8D83-5D7A8F6A1029}");

        static void Reflect(AZ::ReflectContext* context);
        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

        void Activate() override;
        void Deactivate() override;

    private:
        void OnTick(float deltaTime, AZ::ScriptTimePoint time) override;
        bool OnInputChannelEventFiltered(const AzFramework::InputChannel& inputChannel) override;

        void UpdateKeyboardMovement();
        void BeginReload();
        void FireWeapon();

        float m_moveSpeed = 4.2f;
        float m_sprintMultiplier = 1.55f;
        float m_lookSensitivity = 2.1f;
        float m_yaw = 0.0f;
        float m_pitch = 0.0f;

        AZ::Vector2 m_touchMove = AZ::Vector2::CreateZero();
        AZ::Vector2 m_virtualMove = AZ::Vector2::CreateZero();
        AZ::Vector2 m_lookDelta = AZ::Vector2::CreateZero();
        AZ::Vector2 m_moveTouchStart = AZ::Vector2::CreateZero();
        AZ::Vector2 m_lookTouchLast = AZ::Vector2::CreateZero();
        AzFramework::InputChannelId m_moveTouchId = AzFramework::InputChannelId("BCFrontline_InvalidTouch");
        AzFramework::InputChannelId m_lookTouchId = AzFramework::InputChannelId("BCFrontline_InvalidTouch");

        bool m_keyForward = false;
        bool m_keyBack = false;
        bool m_keyLeft = false;
        bool m_keyRight = false;
        bool m_sprinting = false;
        bool m_aiming = false;
        bool m_fireHeld = false;
        bool m_crouched = false;
        bool m_prone = false;
        bool m_reloadRequested = false;
        bool m_jumpRequested = false;
        bool m_switchRequested = false;

        AZ::u32 m_magazineCapacity = 30;
        AZ::u32 m_ammo = 30;
        AZ::u32 m_reserveAmmo = 120;
        AZ::u32 m_weaponIndex = 0;
        float m_fireCooldown = 0.0f;
        float m_reloadTimer = 0.0f;
        float m_verticalVelocity = 0.0f;
        AZ::u8 m_appliedStance = 0;
        AZ::EntityId m_hudCanvas;
    };
}
