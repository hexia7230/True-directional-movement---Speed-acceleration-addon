#pragma once

class InertiaManager
{
public:
	static InertiaManager* GetSingleton()
	{
		static InertiaManager instance;
		return &instance;
	}

	void LoadSettings();
	void UpdateDeltaTime(float a_delta) { _deltaTime = a_delta; }
	
	void ProcessMovementInput(RE::PlayerControlsData* a_data);

private:
	InertiaManager() = default;
	~InertiaManager() = default;
	InertiaManager(const InertiaManager&) = delete;
	InertiaManager& operator=(const InertiaManager&) = delete;

	// Settings
	float _fAccelRate{ 7.0f };
	float _fDecelRate{ 5.0f };
	float _fDirectionChangeMult{ 1.8f };
	float _fSprintAccelMult{ 1.3f };
	float _fSprintDecelMult{ 0.7f };
	bool _bEnableLogging{ false };

	// Runtime state
	float _deltaTime{ 0.0166f };
	float _currentMagnitude{ 0.0f };
	RE::NiPoint2 _lastDirection{ 0.0f, 1.0f };
};
