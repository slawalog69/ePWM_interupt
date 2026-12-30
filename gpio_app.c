



//
// Included Files
//
#include "DSP28x_Project.h"     // Device Headerfile and Examples Include File 
// #include "main.h"
//  #include "params.h"

 #define TOGGLE_PIN_A(PIN) GpioDataRegs.GPATOGGLE.bit.CONCAT(GPIO,PIN) = 1
 #define TOGGLE_PIN_B(PIN) GpioDataRegs.GPBTOGGLE.bit.CONCAT(GPIO,PIN) = 1

 
//#########################
// Enable GPIO outputs on GPIO20,23,24,42  ,
//   (J20 1pin - gpio24,
//   2pin - gpio23,
//   3pin - gpio20
//   B1 -  gpio42)
//#############################
void DBG_Gpio_setup(void) {

  EALLOW;

  GpioCtrlRegs.GPAPUD.bit.GPIO20 = 0;  // Enable pullup on  GPIO20
  GpioDataRegs.GPASET.bit.GPIO20 = 1;  // Load output latch
  GpioCtrlRegs.GPAMUX2.bit.GPIO20 = 0; //  GPIO20 =  GPIO20
  GpioCtrlRegs.GPADIR.bit.GPIO20 = 1;  //  GPIO20 = output

  GpioCtrlRegs.GPAPUD.bit.GPIO23 = 0;  // Enable pullup on  GPIO23
  GpioDataRegs.GPASET.bit.GPIO23 = 1;  // Load output latch
  GpioCtrlRegs.GPAMUX2.bit.GPIO23 = 0; //  GPIO23 =  GPIO23
  GpioCtrlRegs.GPADIR.bit.GPIO23 = 1;  //  GPIO23 = output

  GpioCtrlRegs.GPAPUD.bit.GPIO24 = 0;  // Enable pullup on  GPIO24
  GpioDataRegs.GPASET.bit.GPIO24 = 1;  // Load output latch
  GpioCtrlRegs.GPAMUX2.bit.GPIO24 = 0; //  GPIO24 =  GPIO24
  GpioCtrlRegs.GPADIR.bit.GPIO24 = 1;  //  GPIO24 = output

  GpioCtrlRegs.GPBPUD.bit.GPIO42 = 0;  // Enable pullup on GPIO42
  GpioCtrlRegs.GPBMUX1.bit.GPIO42 = 0; // GPIO42 = GPIO42
  GpioCtrlRegs.GPBDIR.bit.GPIO42 = 1;  // GPIO42 = output
  EDIS;
}

//#########################

//######################### 
void blink_dbg(){ 
    // GpioDataRegs.GPBTOGGLE.bit.GPIO42 = 1; 
    TOGGLE_PIN_B(42);
}

//------------------------------------------------------------------------------
// GPIO: ePWM1..3 (GPIO0-5), CAN (GPIO30/31), SCI-A (GPIO28/29),
// GPIO13 — вход аппаратной аварии (компаратор LM2903).
//------------------------------------------------------------------------------
void App_InitGpio(void)
{
    EALLOW;

    // --- Силовые ШИМ-выходы GPIO0..5 -> EPWM1A/1B..3A/3B (mux = 1) ---
    GpioCtrlRegs.GPAPUD.bit.GPIO0 = 1;         // подтяжки на выходах ключей не нужны
    GpioCtrlRegs.GPAPUD.bit.GPIO1 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO2 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO3 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO4 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO5 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO0  = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO1  = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO2  = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO3  = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO4  = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO5  = 1;
    GpioCtrlRegs.GPADIR.bit.GPIO0   = 1;
    GpioCtrlRegs.GPADIR.bit.GPIO1   = 1;
    GpioCtrlRegs.GPADIR.bit.GPIO2   = 1;
    GpioCtrlRegs.GPADIR.bit.GPIO3   = 1;
    GpioCtrlRegs.GPADIR.bit.GPIO4   = 1;
    GpioCtrlRegs.GPADIR.bit.GPIO5   = 1;

    // --- CAN-A: GPIO30 = CANRXA, GPIO31 = CANTXA (mux = 1, по TI) ---
    GpioCtrlRegs.GPAPUD.bit.GPIO30 = 0;        // подтяжка на RX включена
    GpioCtrlRegs.GPAPUD.bit.GPIO31 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO30 = 1;
    GpioCtrlRegs.GPAMUX2.bit.GPIO31 = 1;

    // --- SCI-A (сервисный UART, заглушка): GPIO28 = RX, GPIO29 = TX ---
    GpioCtrlRegs.GPAPUD.bit.GPIO28 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO29 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO28 = 1;
    GpioCtrlRegs.GPAMUX2.bit.GPIO29 = 1;


    // --- сигналы селектора передач ---    
    // REAR_SW
  GpioCtrlRegs.GPAMUX2.bit.GPIO26 = 0; //  GPIO26 - GPIO
  GpioCtrlRegs.GPADIR.bit.GPIO26 = 0;  //  GPIO26 = inp 
  GpioCtrlRegs.GPACTRL.bit.QUALPRD3 = 0xFA; // 250 x  SYSCLKOUT x 2(~2.8us) 
  GpioCtrlRegs.GPAQSEL2.bit.GPIO26 = 2; // 6 samples (~28us)
  GpioCtrlRegs.GPAPUD.bit.GPIO26 = 1;  // Disable pullup on  GPIO26
 
    // DRIVE_SW
  GpioCtrlRegs.GPAMUX2.bit.GPIO27 = 0; //  GPIO27 - GPIO
  GpioCtrlRegs.GPADIR.bit.GPIO27 = 0;  //  GPIO27 = inp 
 // already set GpioCtrlRegs.GPACTRL.bit.QUALPRD3 = 0xFA; // 250 x  SYSCLKOUT x 2(~2.8us) 
  GpioCtrlRegs.GPAQSEL2.bit.GPIO27 = 2; // 6 samples (~28us)
  GpioCtrlRegs.GPAPUD.bit.GPIO27 = 1;  // Disable pullup on  GPIO27
  

    // --- GPIO13 — вход аварии (mux=0 по сбросу, подтяжка включена) ---
 
  GpioCtrlRegs.GPADIR.bit.GPIO13 = 0;  //  GPIO13 = inp
  GpioCtrlRegs.GPAMUX1.bit.GPIO13 = 0; //  GPIO13 - GPIO 
  GpioCtrlRegs.GPACTRL.bit.QUALPRD1 = 0xFA; // 250 x  SYSCLKOUT x 2(~2.8us) 
  GpioCtrlRegs.GPAQSEL1.bit.GPIO13 = 2; // 6 samples (~28us)
  GpioCtrlRegs.GPAPUD.bit.GPIO13 = 1;  // Disable pullup on  GPIO13

    // BRAKE_sw 
  GpioCtrlRegs.GPADIR.bit.GPIO14 = 0;  //  GPIO14 = inp
  GpioCtrlRegs.GPAMUX1.bit.GPIO14 = 0; //  GPIO14 - GPIO 
 // already set   GpioCtrlRegs.GPACTRL.bit.QUALPRD1 = 0xFA; // 250 x  SYSCLKOUT x 2(~2.8us) 
  GpioCtrlRegs.GPAQSEL1.bit.GPIO14 = 2; // 6 samples (~28us)
  GpioCtrlRegs.GPAPUD.bit.GPIO14 = 1;  // Disable pullup on  GPIO14

    // HOLD_ON    
  GpioCtrlRegs.GPBPUD.bit.GPIO50 = 1;  // Disable  pullup on GPIO50
  GpioCtrlRegs.GPBMUX2.bit.GPIO50 = 0; // GPIO50 = GPIO
  GpioCtrlRegs.GPBDIR.bit.GPIO50 = 1;  // GPIO50 = output
  GpioDataRegs.GPBCLEAR.bit.GPIO50 = 1;  // пока не удерживаем питание

    EDIS;

    
// return NO_ERR;
}
