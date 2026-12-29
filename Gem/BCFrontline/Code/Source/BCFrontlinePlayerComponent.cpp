/*
 * BC Frontline first-person movement and weapon input prototype.
 * Copyright (c) 2026 LocutorCM. All rights reserved.
 */
#include <BCFrontline/BCFrontlinePlayerComponent.h>

#include <AzCore/Component/TransformBus.h>
#include <AzCore/Math/Quaternion.h>
#include <AzCore/Math/Transform.h>
#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/Debug/Trace.h>
#include <AzFramework/Components/CameraBus.h>
#include <AzFramework/Physics/CharacterBus.h>
#include <PhysX/CharacterControllerBus.h>
#include <AzCore/Interface/Interface.h>
#include <AzFramework/Physics/PhysicsScene.h>
#include <AzFramework/Physics/Common/PhysicsSimulatedBody.h>
#include <BCFrontline/BCFrontlineDamageBus.h>
#include <LyShine/Bus/UiCanvasManagerBus.h>
#include <LyShine/Bus/UiCanvasBus.h>

#include <AzFramework/Input/Devices/Keyboard/InputDeviceKeyboard.h>
#include <AzFramework/Input/Devices/Mouse/InputDeviceMouse.h>
#include <AzFramework/Input/Devices/Touch/InputDeviceTouch.h>

#include <AzCore/std/algorithm.h>

namespace BCFrontline
{
    namespace
    {
        constexpr float PitchLimit = 1.48f;
        constexpr float RifleShotInterval = 0.105f;
        constexpr float PistolShotInterval = 0.22f;
        constexpr float ReloadDuration = 1.45f;
    }

    void BCFrontlinePlayerComponent::Reflect(AZ::ReflectContext* context)
    {
        if (auto* serialize = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serialize->Class<BCFrontlinePlayerComponent, AZ::Component>()
                ->Version(1)
                ->Field("Move speed", &BCFrontlinePlayerComponent::m_moveSpeed)
                ->Field("Sprint multiplier", &BCFrontlinePlayerComponent::m_sprintMultiplier)
                ->Field("Look sensitivity", &BCFrontlinePlayerComponent::m_lookSensitivity);
        }
    }

    void BCFrontlinePlayerComponent::GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
    {
        provided.push_back(AZ_CRC_CE("BCFrontlinePlayerInputService"));
    }

    void BCFrontlinePlayerComponent::GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required)
    {
        required.push_back(AZ_CRC_CE("TransformService"));
    }

    void BCFrontlinePlayerComponent::Activate()
    {
        m_yaw = 0.0f;
        m_pitch = 0.0f;
        m_touchMove = AZ::Vector2::CreateZero();
        m_virtualMove = AZ::Vector2::CreateZero();
        m_lookDelta = AZ::Vector2::CreateZero();
        m_moveTouchId = AzFramework::InputChannelId("BCFrontline_InvalidTouch");
        m_lookTouchId = AzFramework::InputChannelId("BCFrontline_InvalidTouch");

        AZ::TickBus::Handler::BusConnect();
        AzFramework::InputChannelEventListener::Connect();
        AZ_Printf("BCFrontline", "FPS player input component active. WASD / mouse and virtual gamepad enabled.\\n");
        UiCanvasManagerBus::BroadcastResult(
            m_hudCanvas, &UiCanvasManagerInterface::LoadCanvas,
            AZStd::string("UI/BCFrontline/BCFrontline_Controls.uicanvas"));
        if (m_hudCanvas.IsValid())
        {
            UiCanvasBus::Event(m_hudCanvas, &UiCanvasInterface::SetEnabled, true);
            UiCanvasBus::Event(m_hudCanvas, &UiCanvasInterface::SetDrawOrder, 100);
        }
        else
        {
            AZ_Warning("BCFrontline", false, "Could not load BC Frontline touch controls canvas.\\n");
        }
    }

    void BCFrontlinePlayerComponent::Deactivate()
    {
        AzFramework::InputChannelEventListener::Disconnect();
        AZ::TickBus::Handler::BusDisconnect();
        if (m_hudCanvas.IsValid())
        {
            UiCanvasManagerBus::Broadcast(&UiCanvasManagerInterface::UnloadCanvas, m_hudCanvas);
            m_hudCanvas.SetInvalid();
        }
    }

    void BCFrontlinePlayerComponent::UpdateKeyboardMovement()
    {
        // Keyboard movement is combined with the left virtual touch stick in OnTick.
    }

    void BCFrontlinePlayerComponent::BeginReload()
    {
        if (m_reloadTimer <= 0.0f && m_ammo < m_magazineCapacity && m_reserveAmmo > 0)
        {
            m_reloadTimer = ReloadDuration;
            m_fireHeld = false;
            AZ_Printf("BCFrontline", "Reload started.\n");
        }
    }

    void BCFrontlinePlayerComponent::FireWeapon()
    {
        if (m_reloadTimer > 0.0f || m_fireCooldown > 0.0f)
        {
            return;
        }

        if (m_ammo == 0)
        {
            BeginReload();
            return;
        }

        --m_ammo;
        m_fireCooldown = m_weaponIndex == 0 ? RifleShotInterval : PistolShotInterval;
        AZ_Printf("BCFrontline", "Weapon %u fired. Magazine: %u / %u.\n",
            m_weaponIndex + 1, m_ammo, m_magazineCapacity);
        
        // Hitscan query against the active O3DE physics scene.
        AZ::Transform playerTransform = AZ::Transform::Identity();
        AZ::TransformBus::EventResult(
            playerTransform, GetEntityId(), &AZ::TransformBus::Events::GetWorldTM);

        AzPhysics::RayCastRequest request;
        request.m_start = playerTransform.GetTranslation();
        request.m_direction = playerTransform.GetBasisY().GetNormalized();
        request.m_distance = 150.0f;
        request.m_filterCallback = [playerId = GetEntityId()](
            const AzPhysics::SimulatedBody* body, [[maybe_unused]] const Physics::Shape* shape)
        {
            return body && body->GetEntityId() != playerId
                ? AzPhysics::SceneQuery::QueryHitType::Block
                : AzPhysics::SceneQuery::QueryHitType::None;
        };

        if (auto* sceneInterface = AZ::Interface<AzPhysics::SceneInterface>::Get())
        {
            const AzPhysics::SceneHandle sceneHandle =
                sceneInterface->GetSceneHandle(AzPhysics::DefaultPhysicsSceneName);
            if (sceneHandle != AzPhysics::InvalidSceneHandle)
            {
                const AzPhysics::SceneQueryHits hits = sceneInterface->QueryScene(sceneHandle, &request);
                if (hits && !hits.m_hits.empty())
                {
                    const auto& hit = hits.m_hits.front();
                    DamageRequestBus::Event(
                        hit.m_entityId, &DamageRequests::ApplyDamage,
                        m_weaponIndex == 0 ? 25.0f : 40.0f, hit.m_position);
                    AZ_Printf("BCFrontline", "Hitscan impact on entity %s.\\n",
                        hit.m_entityId.ToString().c_str());
                }
            }
        }
    }

    void BCFrontlinePlayerComponent::OnTick(float deltaTime, AZ::ScriptTimePoint)
    {
        if (deltaTime <= 0.0f)
        {
            return;
        }

        m_fireCooldown = AZStd::max(0.0f, m_fireCooldown - deltaTime);

        if (m_reloadRequested)
        {
            BeginReload();
            m_reloadRequested = false;
        }

        if (m_reloadTimer > 0.0f)
        {
            m_reloadTimer = AZStd::max(0.0f, m_reloadTimer - deltaTime);
            if (m_reloadTimer == 0.0f)
            {
                const AZ::u32 needed = m_magazineCapacity - m_ammo;
                const AZ::u32 loaded = AZStd::min(needed, m_reserveAmmo);
                m_ammo += loaded;
                m_reserveAmmo -= loaded;
                AZ_Printf("BCFrontline", "Reload complete. Magazine: %u / %u. Reserve: %u.\n",
                    m_ammo, m_magazineCapacity, m_reserveAmmo);
            }
        }
        else if (m_fireHeld)
        {
            FireWeapon();
        }

        if (m_switchRequested)
        {
            m_weaponIndex = (m_weaponIndex + 1) % 2;
            m_magazineCapacity = m_weaponIndex == 0 ? 30 : 12;
            m_ammo = m_magazineCapacity;
            m_reserveAmmo = m_weaponIndex == 0 ? 120 : 48;
            m_reloadTimer = 0.0f;
            m_switchRequested = false;
            AZ_Printf("BCFrontline", "Switched to %s.\n", m_weaponIndex == 0 ? "rifle" : "sidearm");
        }

        // Look input is accumulated by the input listener. Yaw rotates around Z;
        // pitch is applied to the player camera transform in this first prototype.
        m_yaw -= m_lookDelta.GetX() * m_lookSensitivity;
        m_pitch = AZStd::clamp(m_pitch - m_lookDelta.GetY() * m_lookSensitivity, -PitchLimit, PitchLimit);
        m_lookDelta = AZ::Vector2::CreateZero();

        AZ::Vector2 movement = m_touchMove + m_virtualMove;
        movement.SetX(movement.GetX() + (m_keyRight ? 1.0f : 0.0f) - (m_keyLeft ? 1.0f : 0.0f));
        movement.SetY(movement.GetY() + (m_keyForward ? 1.0f : 0.0f) - (m_keyBack ? 1.0f : 0.0f));
        if (movement.GetLength() > 1.0f)
        {
            movement.Normalize();
        }

        AZ::Transform world = AZ::Transform::Identity();
        AZ::TransformBus::EventResult(world, GetEntityId(), &AZ::TransformBus::Events::GetWorldTM);

        const AZ::Quaternion yawRotation = AZ::Quaternion::CreateRotationZ(m_yaw);
        const AZ::Vector3 forward = yawRotation.TransformVector(AZ::Vector3(0.0f, 1.0f, 0.0f));
        const AZ::Vector3 right = yawRotation.TransformVector(AZ::Vector3(1.0f, 0.0f, 0.0f));
        const float speed = m_moveSpeed * (m_sprinting ? m_sprintMultiplier : 1.0f);
        AZ::Vector3 position = world.GetTranslation();
        position += (right * movement.GetX() + forward * movement.GetY()) * speed * deltaTime;

        const AZ::Quaternion orientation = yawRotation * AZ::Quaternion::CreateRotationX(m_pitch);
        world.SetRotation(orientation);
        AZ::TransformBus::Event(GetEntityId(), &AZ::TransformBus::Events::SetWorldRotationQuaternion, orientation);

        // Prefer the PhysX character controller when one is attached to this entity.
        // It supplies collision-aware movement; the transform fallback keeps editor
        // prototyping possible before the controller component is added.
        if (Physics::CharacterRequestBus::HasHandlers(GetEntityId()))
        {
            AZ::Vector3 observedVelocity = AZ::Vector3::CreateZero();
            Physics::CharacterRequestBus::EventResult(
                observedVelocity, GetEntityId(), &Physics::CharacterRequests::GetVelocity);

            if (observedVelocity.GetZ() > -0.10f && observedVelocity.GetZ() < 0.10f && m_verticalVelocity <= 0.0f)
            {
                m_verticalVelocity = 0.0f;
            }
            if (m_jumpRequested && (observedVelocity.GetZ() > -0.15f && observedVelocity.GetZ() < 0.15f))
            {
                m_verticalVelocity = 6.2f;
            }
            m_verticalVelocity -= 18.0f * deltaTime;

            const AZ::Vector3 desiredVelocity =
                (right * movement.GetX() + forward * movement.GetY()) * speed
                + AZ::Vector3(0.0f, 0.0f, m_verticalVelocity);
            Physics::CharacterRequestBus::Event(
                GetEntityId(), &Physics::CharacterRequests::AddVelocityForTick, desiredVelocity);

            const AZ::u8 stance = m_prone ? 2 : (m_crouched ? 1 : 0);
            if (stance != m_appliedStance)
            {
                const float height = stance == 2 ? 0.72f : (stance == 1 ? 1.15f : 1.8f);
                PhysX::CharacterControllerRequestBus::Event(
                    GetEntityId(), &PhysX::CharacterControllerRequests::Resize, height);
                m_appliedStance = stance;
            }
        }
        else
        {
            world.SetTranslation(position);
            AZ::TransformBus::Event(GetEntityId(), &AZ::TransformBus::Events::SetWorldTM, world);
        }

        // Camera FOV responds to ADS even before a weapon view model is attached.
        Camera::CameraRequestBus::Event(
            GetEntityId(), &Camera::CameraRequestBus::Events::SetFovRadians,
            m_aiming ? 0.785398f : 1.221730f);

        m_jumpRequested = false;
    }

    bool BCFrontlinePlayerComponent::OnInputChannelEventFiltered(const AzFramework::InputChannel& channel)
    {
        using namespace AzFramework;
        const InputChannelId& id = channel.GetInputChannelId();
        const bool began = channel.GetState() == InputChannel::State::Began;
        const bool ended = channel.GetState() == InputChannel::State::Ended;
        const float value = channel.GetValue();

        // Named VirtualGamepad button channels are ready to be assigned by UI
        // VirtualGamepadButtonComponent elements in the O3DE canvas.
        if (id == InputChannelId("virtual_gamepad_button_fire")) m_fireHeld = !ended;
        else if (id == InputChannelId("virtual_gamepad_button_aim")) m_aiming = !ended;
        else if (id == InputChannelId("virtual_gamepad_button_reload") && began) m_reloadRequested = true;
        else if (id == InputChannelId("virtual_gamepad_button_jump") && began) m_jumpRequested = true;
        else if (id == InputChannelId("virtual_gamepad_button_crouch")) m_crouched = !ended;
        else if (id == InputChannelId("virtual_gamepad_button_prone")) m_prone = !ended;
        else if (id == InputChannelId("virtual_gamepad_button_sprint")) m_sprinting = !ended;
        else if (id == InputChannelId("virtual_gamepad_button_switch") && began) m_switchRequested = true;
        else if (id == InputChannelId("virtual_gamepad_button_grenade") && began)
            AZ_Printf("BCFrontline", "Grenade input received; throwable actor is not implemented yet.\\n");
        else if (id == InputChannelId("virtual_gamepad_button_interact") && began)
            AZ_Printf("BCFrontline", "Interact input received.\\n");
        else if (id == InputChannelId("virtual_gamepad_button_pause") && began)
            AZ_Printf("BCFrontline", "Pause input received; pause menu is not implemented yet.\\n");


        // The O3DE VirtualGamepad canvas publishes named axes from its two thumbsticks.
        if (id == InputChannelId("virtual_gamepad_thumbstick_l_x"))
        {
            m_virtualMove.SetX(value);
            return false;
        }
        if (id == InputChannelId("virtual_gamepad_thumbstick_l_y"))
        {
            m_virtualMove.SetY(value);
            return false;
        }
        if (id == InputChannelId("virtual_gamepad_thumbstick_r_x"))
        {
            m_lookDelta.SetX(m_lookDelta.GetX() + value * 0.025f);
            return false;
        }
        if (id == InputChannelId("virtual_gamepad_thumbstick_r_y"))
        {
            m_lookDelta.SetY(m_lookDelta.GetY() + value * 0.025f);
            return false;
        }

        if (id == InputDeviceKeyboard::Key::AlphanumericW) m_keyForward = !ended;
        else if (id == InputDeviceKeyboard::Key::AlphanumericS) m_keyBack = !ended;
        else if (id == InputDeviceKeyboard::Key::AlphanumericA) m_keyLeft = !ended;
        else if (id == InputDeviceKeyboard::Key::AlphanumericD) m_keyRight = !ended;
        else if (id == InputDeviceKeyboard::Key::ModifierShiftL) m_sprinting = !ended;
        else if (id == InputDeviceKeyboard::Key::AlphanumericR && began) m_reloadRequested = true;
        else if (id == InputDeviceKeyboard::Key::AlphanumericQ && began) m_switchRequested = true;
        else if (id == InputDeviceKeyboard::Key::EditSpace && began) m_jumpRequested = true;
        else if (id == InputDeviceKeyboard::Key::AlphanumericC) m_crouched = !ended;
        else if (id == InputDeviceKeyboard::Key::AlphanumericZ) m_prone = !ended;
        else if (id == InputDeviceMouse::Button::Left) m_fireHeld = !ended;
        else if (id == InputDeviceMouse::Button::Right) m_aiming = !ended;
        else if (id == InputDeviceMouse::Movement::X) m_lookDelta.SetX(m_lookDelta.GetX() + value * 0.0025f);
        else if (id == InputDeviceMouse::Movement::Y) m_lookDelta.SetY(m_lookDelta.GetY() + value * 0.0025f);

        if (id == InputDeviceTouch::Touch::Index0 || id == InputDeviceTouch::Touch::Index1)
        {
            const InputChannel::PositionData2D* positionData = channel.GetCustomData<InputChannel::PositionData2D>();
            if (!positionData)
            {
                return false;
            }

            const AZ::Vector2 point = positionData->m_normalizedPosition;
            if (began)
            {
                if (point.GetX() < 0.5f && m_moveTouchId.GetNameCrc32() == InputChannelId("BCFrontline_InvalidTouch").GetNameCrc32())
                {
                    m_moveTouchId = id;
                    m_moveTouchStart = point;
                    m_touchMove = AZ::Vector2::CreateZero();
                }
                else if (point.GetX() >= 0.5f && m_lookTouchId.GetNameCrc32() == InputChannelId("BCFrontline_InvalidTouch").GetNameCrc32())
                {
                    m_lookTouchId = id;
                    m_lookTouchLast = point;
                }
            }
            else if (id == m_moveTouchId)
            {
                if (ended)
                {
                    m_moveTouchId = InputChannelId("BCFrontline_InvalidTouch");
                    m_touchMove = AZ::Vector2::CreateZero();
                }
                else
                {
                    AZ::Vector2 delta = point - m_moveTouchStart;
                    m_touchMove.SetX(AZStd::clamp(delta.GetX() * 5.0f, -1.0f, 1.0f));
                    m_touchMove.SetY(AZStd::clamp(-delta.GetY() * 5.0f, -1.0f, 1.0f));
                }
            }
            else if (id == m_lookTouchId)
            {
                if (ended)
                {
                    m_lookTouchId = InputChannelId("BCFrontline_InvalidTouch");
                }
                else
                {
                    const AZ::Vector2 delta = point - m_lookTouchLast;
                    m_lookDelta += AZ::Vector2(delta.GetX() * 8.0f, delta.GetY() * 8.0f);
                    m_lookTouchLast = point;
                }
            }
        }

        return false;
    }
}
