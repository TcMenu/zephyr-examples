#include <zephyr/kernel.h>
#include <TaskManagerIO.h>

#include "BasicIoAbstraction.h"
#include "IoLogging.h"
#include "TcMenuBuilder.h"
#include "zephyr/drivers/gpio.h"
#include "zephyr/drivers/spi.h"
#include "zephyrOled_menu.h"

#define ZEPHYR_USER DT_PATH(zephyr_user)

const struct device* spiBus = DEVICE_DT_GET(DT_NODELABEL(spi1));

static const gpio_dt_spec greenLed = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
static const gpio_dt_spec blueLed  = GPIO_DT_SPEC_GET(DT_ALIAS(led1), gpios);
static const gpio_dt_spec userBtn  = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);
static const gpio_dt_spec csPin  = GPIO_DT_SPEC_GET(ZEPHYR_USER, disp_cs_gpios);
static const gpio_dt_spec dcPin  = GPIO_DT_SPEC_GET(ZEPHYR_USER, disp_dc_gpios);
static const gpio_dt_spec rstPin = GPIO_DT_SPEC_GET(ZEPHYR_USER, disp_rst_gpios);

static const gpio_dt_spec pc8  = GPIO_DT_SPEC_GET_BY_IDX(ZEPHYR_USER, extra_gpios, 0);
static const gpio_dt_spec pc9  = GPIO_DT_SPEC_GET_BY_IDX(ZEPHYR_USER, extra_gpios, 1);
static const gpio_dt_spec pc10 = GPIO_DT_SPEC_GET_BY_IDX(ZEPHYR_USER, extra_gpios, 2);

static bool value1 = false, value2 = false;

// Declaring as extern any custom RtCalls and scroll variables
//                             "12345678901234567890123456789012345678901234567890123456789012345678901234567890"
static char strScrollItems[] = "Test 123  Test 234  Test 432 Hello     Boom      In room   Sound      ";

void buildMenu(TcMenuBuilder& builder) {
    builder.usingDynamicEEPROMStorage()
        .analogBuilder(MENU_COUNT_ID, "Count", DONT_SAVE, MenuFlags().readOnly(), 0, nullptr)
            .offset(0).divisor(1).step(1).maxValue(255).unit("tms").endItem()
        .actionItem(MENU_ADD_ID, "Add", NoMenuFlags, tcAdded_onAddToCount)
        .subMenu(MENU_EXTRA_ITEMS_ID, "Extra Items", NoMenuFlags, nullptr)
            .scrollChoiceBuilder(MENU_CHOICES_ID, "Choices", DONT_SAVE, NoMenuFlags, 0, nullptr).fromRamChoices(strScrollItems, 5, 10).endItem()
            .boolItem(MENU_YES_OR_NO_ID, "YesOrNo", DONT_SAVE, NAMING_YES_NO, NoMenuFlags, false, nullptr)
            .largeNumberItem(MENU_LARGE_NUM_ID, "LargeNum", DONT_SAVE, LargeFixedNumber(8, 3, 0U, 0U, false), true, NoMenuFlags, nullptr)
            .floatItem(MENU_FLOAT_ID, "Float", DONT_SAVE, 1, NoMenuFlags, 0.0, nullptr)
            .rgb32Item(MENU_RGB_ID, "RGB", DONT_SAVE, false, NoMenuFlags, RgbColor32(255, 255, 255), nullptr)
            .endSub();
}

void tcAdded_onAddToCount(int id) {
    uint8_t count = getMenuCount().getCurrentValue();
    count++;
    getMenuCount().setCurrentValue(count);
}


int main()
{
    tmInitAtomics();

    appendIoaPin(ZephyrGpioMapping(greenLed, 1));
    appendIoaPin(ZephyrGpioMapping(blueLed, 2));
    appendIoaPin(ZephyrGpioMapping(userBtn, 3));
    appendIoaPin(ZephyrGpioMapping(csPin, 4));
    appendIoaPin(ZephyrGpioMapping(dcPin, 5));
    appendIoaPin(ZephyrGpioMapping(rstPin, 6));
    appendIoaPin(ZephyrGpioMapping(pc8, 8));
    appendIoaPin(ZephyrGpioMapping(pc9, 9));
    appendIoaPin(ZephyrGpioMapping(pc10, 10));

    internalDigitalDevice().pinMode(1, OUTPUT);
    internalDigitalDevice().pinMode(2, OUTPUT);
    internalDigitalDevice().pinMode(3,INPUT);

    setupMenu();

    taskManager.schedule(repeatMillis(200), [] {
        internalDigitalDevice().digitalWriteS(1, value2);
        value2 = !value2;
    });
    taskManager.schedule(repeatSeconds(1), [] {
        internalDigitalDevice().digitalWriteS(2, value1);
    });

    setTitlePressedCallback([](int id) {
        showVersionDialog(&applicationInfo);
    });

    while (true) {
        taskManager.runLoop();
    }

    return 0;
}
