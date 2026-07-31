#include "InertiaManager.h"

void InertiaManager::LoadSettings()
{
	constexpr auto path = L"Data/SKSE/Plugins/TSpeed.ini";

	CSimpleIniA ini;
	ini.SetUnicode();
	SI_Error rc = ini.LoadFile(path);

	if (rc >= 0) {
		_fAccelRate = static_cast<float>(ini.GetDoubleValue("Acceleration", "fAccelRate", 7.0));
		_fDecelRate = static_cast<float>(ini.GetDoubleValue("Acceleration", "fDecelRate", 5.0));
		_fDirectionChangeMult = static_cast<float>(ini.GetDoubleValue("Acceleration", "fDirectionChangeMult", 1.8));

		_fSprintAccelMult = static_cast<float>(ini.GetDoubleValue("Sprint", "fSprintAccelMult", 1.3));
		_fSprintDecelMult = static_cast<float>(ini.GetDoubleValue("Sprint", "fSprintDecelMult", 0.7));

		_bEnableLogging = ini.GetBoolValue("Debug", "bEnableLogging", false);

		logger::info("Settings loaded from TSpeed.ini: Accel={}, Decel={}, DirMult={}", _fAccelRate, _fDecelRate, _fDirectionChangeMult);
	} else {
		logger::info("TSpeed.ini not found or failed to load. Using defaults.");
	}
}

void InertiaManager::ProcessMovementInput(RE::PlayerControlsData* a_data)
{
	if (!a_data) {
		return;
	}

	auto player = RE::PlayerCharacter::GetSingleton();
	if (!player || !player->Is3DLoaded() || player->IsDead()) {
		return;
	}

	// Check if sprinting
	bool isSprinting = player->IsSprinting();
	float accelRate = _fAccelRate * (isSprinting ? _fSprintAccelMult : 1.0f);
	float decelRate = _fDecelRate * (isSprinting ? _fSprintDecelMult : 1.0f);

	RE::NiPoint2 currentVec = a_data->moveInputVec;
	float targetMag = currentVec.Length();

	RE::NiPoint2 currentDir;
	if (targetMag > 0.001f) {
		currentDir = currentVec / targetMag;

		// Rapid direction change check (dot product < -0.3)
		float dot = _lastDirection.x * currentDir.x + _lastDirection.y * currentDir.y;
		if (dot < -0.3f) {
			decelRate *= _fDirectionChangeMult;
		}

		_lastDirection = currentDir;
	} else {
		currentDir = _lastDirection;
	}

	// Frame time clamping to avoid spiral of death
	float dt = std::clamp(_deltaTime, 0.001f, 0.1f);

	if (_currentMagnitude < targetMag) {
		// Accelerating
		float alpha = 1.0f - std::exp(-accelRate * dt);
		_currentMagnitude = std::lerp(_currentMagnitude, targetMag, alpha);
	} else {
		// Decelerating (Inertia/Momentum)
		float alpha = 1.0f - std::exp(-decelRate * dt);
		_currentMagnitude = std::lerp(_currentMagnitude, targetMag, alpha);
	}

	// Apply smoothed magnitude to movement vector
	a_data->moveInputVec = currentDir * _currentMagnitude;

	if (_bEnableLogging) {
		logger::trace("TargetMag: {:.2f}, CurrentMag: {:.2f}, Vec: ({:.2f}, {:.2f})", targetMag, _currentMagnitude, a_data->moveInputVec.x, a_data->moveInputVec.y);
	}
}
