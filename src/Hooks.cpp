#include "Hooks.h"
#include "InertiaManager.h"

namespace Hooks
{
	void MovementHook::ProcessThumbstick(RE::MovementHandler* a_this, RE::ThumbstickEvent* a_event, RE::PlayerControlsData* a_data)
	{
		// Forward to previous hook in chain (TDM hook)
		_ProcessThumbstick(a_this, a_event, a_data);

		// Apply inertia/momentum to the moveInputVec
		InertiaManager::GetSingleton()->ProcessMovementInput(a_data);
	}

	void MovementHook::ProcessButton(RE::MovementHandler* a_this, RE::ButtonEvent* a_event, RE::PlayerControlsData* a_data)
	{
		// Forward to previous hook in chain (TDM hook)
		_ProcessButton(a_this, a_event, a_data);

		// Apply inertia/momentum to the moveInputVec
		InertiaManager::GetSingleton()->ProcessMovementInput(a_data);
	}

	void PlayerCharacterHook::Update(RE::Actor* a_this, float a_delta)
	{
		_Update(a_this, a_delta);

		if (a_this && a_this->IsPlayerRef()) {
			InertiaManager::GetSingleton()->UpdateDeltaTime(a_delta);
		}
	}

	void Install()
	{
		logger::info("Installing TSpeed hooks..."sv);

		MovementHook::Hook();
		PlayerCharacterHook::Hook();

		logger::info("TSpeed hooks installed successfully."sv);
	}
}
