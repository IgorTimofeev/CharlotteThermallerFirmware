#pragma once

#include <esp_log.h>
#include <esp_adc/adc_oneshot.h>

#include <YOBA/Core.hpp>
#include <YOBA/Rendering.hpp>
#include <YOBA/UI.hpp>
#include <YOBA/Hardware.hpp>

#include <AudioPlayer.hpp>
#include <Buzzer.hpp>
#include <ADCVoltmeter.hpp>

#include "Config.hpp"
#include "UI/Menu/MenuRoute.hpp"
#include "UI/ThermalView.hpp"
#include "UI/Menu/Menu.hpp"
#include "Hardware/MLX90640/MLX90640.hpp"
#include "Hardware/Joystick/Joystick.hpp"
#include "Settings/Settings.hpp"

namespace pizda {
	using namespace YOBA;

	class Thermaller {
		public:
			static Thermaller& getInstance();

			[[noreturn]] void start();

			// -------------------------------- Hardware --------------------------------

			SPIDisplayInterface displayInterface {};
			ST7789Display display {};
			RGB565BufferedRenderer renderer {};

			// Thermal sensor
			MLX90640 MLX {};

			// Battery
			TransistorControlledADCVoltmeter batteryVoltmeter {};
			ADCBattery battery {};

			// Audio
			Buzzer buzzer {
				config::Buzzer::gpio,
				config::Buzzer::channel
			};

			AudioPlayer audioPlayer { &buzzer };

			// Joystick
			Joystick joystick {};

			// -------------------------------- UI --------------------------------

			Application application {};
			ThermalView thermalView {};
			uint8_t FPS = 0;

			void setRoute(const MenuRoute route);

			// -------------------------------- Other shit --------------------------------

			i2c_master_bus_handle_t I2CMasterBus {};
			adc_oneshot_unit_handle_t ADCOneshotUnit1 {};

			Settings settings;

		private:
			constexpr static auto _logTag = "Thermaller";

			Thermaller() = default;

			Menu* _menu = nullptr;
			SizeAnimation _menuAnimation {};

			int64_t _batteryTickTime = 0;
			void batteryTick();
	};
}