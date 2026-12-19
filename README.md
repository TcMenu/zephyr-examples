## TcMenu exmaples and starter projects for Zephyr West

In this repository we host Zephyr West starter/example projects for tcMenu framework. Presently, they are tested on an STM32F4 devices with our LED driver and a rotary encoder. If you're on the same development board as the example it should work out of the box. Otherwise, I've tried to document how to start out in Zephyr West.

You can read about how our libraries integrate with Zephyr west here - https://www.thecoderscorner.com/products/arduino-libraries/integrations/zephyr-integration/

## Example: tmtest

This example shows how to use tcMenu on Zephyr with a rotary encoder and OLED screen (using our own display driver). It has a simple fluent API menu and implements a simple title click callback showing the version dialog.

## What is TcMenu?

TcMenu is a framework with a web based embedded menu designer to build your initial UI/menu structure. Generally speaking the output code will run right away on any working STMCube setup following this page. It rapidly generates a moderately capable UI with exceptionally low footprint.

* Structured menus (settings, calibration, control panels).
* Fast onboarding with web based menu designer.
* No allocation outside of setup, heap is exceptionally stable.
* OLED, LTDC, SPI-TFT, LCD devices needing a simple grid based UI.
* TaskManagerIO allows for simple scheduling and is RTOS safe.
* Products where predictability matters more than animation.

## Required software

You'll need a full Zephyr west environment installed onto your development system. Along with that you'll need an IDE that understand CMake and optionally understands Zephyr too. I tend to use CLion, but I'm sure others would work equally well.

## Adding the tcMenu framework libraries.

In your `CMakeLists.txt` you'll need to add the following in order to include all of our libraries:

```
set(BUILD_FOR_ZEPHYR_WEST "ON" CACHE PATH "Enables the zephyr environment in our build")
set(TCMENU_LIBS_DIR "/Users/dave/source/tcLibraryDev/cmakeProject/lib" CACHE PATH "Path to TcMenu libraries")
set(TCMENU_MBED_LIBS_DIR "/Users/dave/source/tcLibraryDev/cmakeProject/mbed_lib" CACHE PATH "Path to TcMenu libraries")

add_subdirectory(${TCMENU_LIBS_DIR}/TcMenuLog/cmake TcMenuLog)
add_subdirectory(${TCMENU_LIBS_DIR}/TaskManagerIO/cmake TaskManagerIO)
add_subdirectory(${TCMENU_LIBS_DIR}/IoAbstraction/cmake IoAbstraction)
add_subdirectory(${TCMENU_LIBS_DIR}/tcUnicodeHelper/cmake tcUnicodeHelper)
add_subdirectory(${TCMENU_LIBS_DIR}/tcMenu/cmake tcMenu)
add_subdirectory(${TCMENU_MBED_LIBS_DIR}/Adafruit-GFX-mbed-fork/cmake AdafruitGFXNativePort)

target_link_libraries(app PRIVATE
    TcMenuLog
    TaskManagerIO
    IoAbstraction
    tcUnicodeHelper
    tcMenu
        AdafruitGFXNativePort
)
```

## IoAbstraction differences

The main difference for Zephyr West is that you must map each GPIO that you want to use to a pin number. There is an example here from an STM32 example, but it should be quickly evident how it would work elsewhere. Note that by default pin must be between 0..15, you can extend this by setting `ZEPHYR_IOA_GPIO_ARR_SIZE` to a larger value.

```
// step 1 - globally map a GPIO
static const gpio_dt_spec greenLed = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

// step 2 - during setup map it to IoAbstraction
void setup() {
    appendIoaPin(ZephyrGpioMapping(greenLed, 1));
}
```

Platform Integration is fully documented here - https://www.thecoderscorner.com/products/arduino-libraries/integrations/zephyr-integration/
