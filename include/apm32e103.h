#ifndef __APM32E103_H
#define __APM32E103_H


// ============================================
// Базовые адреса периферии
// ============================================
#define PERIPH_BASE           (0x40000000UL)
#define APB1PERIPH_BASE       PERIPH_BASE
#define APB2PERIPH_BASE       (0x40010000UL)
#define AHBPERIPH_BASE        (0x40020000UL)

// RCC (Reset and Clock Control)
#define RCC_BASE              (AHBPERIPH_BASE + 0x1000UL)

// FLASH
#define FLASH_R_BASE          (AHBPERIPH_BASE + 0x2000UL)

// GPIO Ports
#define GPIOA_BASE            (APB2PERIPH_BASE + 0x0800UL)
#define GPIOB_BASE            (APB2PERIPH_BASE + 0x0C00UL)
#define GPIOC_BASE            (APB2PERIPH_BASE + 0x1000UL)
#define GPIOD_BASE            (APB2PERIPH_BASE + 0x1400UL)
#define GPIOE_BASE            (APB2PERIPH_BASE + 0x1800UL)
#define GPIOF_BASE            (APB2PERIPH_BASE + 0x1C00UL)
#define GPIOG_BASE            (APB2PERIPH_BASE + 0x2000UL)

// USART
#define USART1_BASE           (APB2PERIPH_BASE + 0x3800UL)
#define USART2_BASE           (APB1PERIPH_BASE + 0x4400UL)
#define USART3_BASE           (APB1PERIPH_BASE + 0x4800UL)

// I2C
#define I2C1_BASE             (APB1PERIPH_BASE + 0x5400UL)
#define I2C2_BASE             (APB1PERIPH_BASE + 0x5800UL)

// SPI
#define SPI1_BASE             (APB2PERIPH_BASE + 0x3000UL)
#define SPI2_BASE             (APB1PERIPH_BASE + 0x3800UL)


// TIM on APB2
#define TIM1_BASE             (APB2PERIPH_BASE + 0x2C00UL)

// TIM on APB1
#define TIM2_BASE             (APB1PERIPH_BASE + 0x0000UL)
#define TIM3_BASE             (APB1PERIPH_BASE + 0x0400UL)
#define TIM4_BASE             (APB1PERIPH_BASE + 0x0800UL)


// System Control Space Base Address
#define SCS_BASE              (0xE000E000UL) 

// SysTick
#define SysTick_BASE          (SCS_BASE + 0x0010UL)

// NVIC
#define NVIC_BASE             (SCS_BASE + 0x0100UL)



// ============================================
// Структуры регистров
// ============================================

// GPIO структура
typedef struct {
    volatile uint32_t CRL;    // Port configuration register low (pins 0-7)
    volatile uint32_t CRH;    // Port configuration register high (pins 8-15)
    volatile uint32_t IDR;    // Port input data register
    volatile uint32_t ODR;    // Port output data register
    volatile uint32_t BSRR;   // Port bit set/reset register
    volatile uint32_t BRR;    // Port bit reset register
    volatile uint32_t LCKR;   // Port configuration lock register
} GPIO_TypeDef;

// USART структура
typedef struct {
    volatile uint32_t SR;     // Status register
    volatile uint32_t DR;     // Data register
    volatile uint32_t BRR;    // Baud rate register
    volatile uint32_t CR1;    // Control register 1
    volatile uint32_t CR2;    // Control register 2
    volatile uint32_t CR3;    // Control register 3
    volatile uint32_t GTPR;   // Guard time and prescaler register
} USART_TypeDef;

// RCC структура
typedef struct {
    volatile uint32_t CR;         // Clock control register
    volatile uint32_t CFGR;       // Clock configuration register
    volatile uint32_t CIR;        // Clock interrupt register
    volatile uint32_t APB2RSTR;   // APB2 peripheral reset register
    volatile uint32_t APB1RSTR;   // APB1 peripheral reset register
    volatile uint32_t AHBENR;     // AHB peripheral clock enable register
    volatile uint32_t APB2ENR;    // APB2 peripheral clock enable register
    volatile uint32_t APB1ENR;    // APB1 peripheral clock enable register
    volatile uint32_t BDCR;       // Backup domain control register
    volatile uint32_t CSR;        // Control/status register
} RCC_TypeDef;

// FLASH структура
typedef struct {
    volatile uint32_t ACR;        // Flash access control register
    volatile uint32_t KEYR;       // Flash key register
    volatile uint32_t OPTKEYR;    // Flash option key register
    volatile uint32_t SR;         // Status register
    volatile uint32_t CR;         // Control register
    volatile uint32_t AR;         // Address register
    uint32_t RESERVED;            // Reserved offset 0x18
    volatile uint32_t OBR;        // Option byte register
    volatile uint32_t WRPR;       // Write protection register
} FLASH_TypeDef;

// I2C структура
typedef struct {
    volatile uint32_t CR1;        // Control register 1
    volatile uint32_t CR2;        // Control register 2
    volatile uint32_t OAR1;       // Own address register 1
    volatile uint32_t OAR2;       // Own address register 2
    volatile uint32_t DR;         // Data register
    volatile uint32_t SR1;        // Status register 1
    volatile uint32_t SR2;        // Status register 2
    volatile uint32_t CCR;        // Clock control register
    volatile uint32_t TRISE;      // TRISE register
} I2C_TypeDef;



/* TIMER структура  */
typedef struct
{
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMCR;
    volatile uint32_t DIER;
    volatile uint32_t SR;
    volatile uint32_t EGR;
    volatile uint32_t CCMR1;
    volatile uint32_t CCMR2;
    volatile uint32_t CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC;
    volatile uint32_t ARR;
    volatile uint32_t RCR;
    volatile uint32_t CCR1;
    volatile uint32_t CCR2;
    volatile uint32_t CCR3;
    volatile uint32_t CCR4;
    volatile uint32_t BDTR;
    volatile uint32_t DCR;
    volatile uint32_t DMAR;
} TIM_TypeDef;


typedef struct
{
  volatile uint32_t ISER[8];                 /*!< Offset: 0x000 (R/W)  Interrupt Set Enable Register           */
       uint32_t RESERVED0[24];
  volatile uint32_t ICER[8];                 /*!< Offset: 0x080 (R/W)  Interrupt Clear Enable Register         */
       uint32_t RESERVED1[24];
  volatile uint32_t ISPR[8];                 /*!< Offset: 0x100 (R/W)  Interrupt Set Pending Register          */
       uint32_t RESERVED2[24];
  volatile uint32_t ICPR[8];                 /*!< Offset: 0x180 (R/W)  Interrupt Clear Pending Register        */
       uint32_t RESERVED3[24];
  volatile uint32_t IABR[8];                 /*!< Offset: 0x200 (R/W)  Interrupt Active bit Register           */
       uint32_t RESERVED4[56];
  volatile uint8_t  IP[240];                 /*!< Offset: 0x300 (R/W)  Interrupt Priority Register (8Bit wide) */
       uint32_t RESERVED5[644];
  volatile  uint32_t STIR;                    /*!< Offset: 0xE00 ( /W)  Software Trigger Interrupt Register     */
}  NVIC_Type;


/* SysTick структура */
typedef struct
{
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_Type;



/*******************  Bit definition for TIM_CR1 register  ********************/
#define  TIM_CR1_CEN                         ((uint16_t)0x0001)            /*!< Counter enable */
#define  TIM_CR1_UDIS                        ((uint16_t)0x0002)            /*!< Update disable */
#define  TIM_CR1_URS                         ((uint16_t)0x0004)            /*!< Update request source */
#define  TIM_CR1_OPM                         ((uint16_t)0x0008)            /*!< One pulse mode */
#define  TIM_CR1_DIR                         ((uint16_t)0x0010)            /*!< Direction */

#define  TIM_CR1_CMS                         ((uint16_t)0x0060)            /*!< CMS[1:0] bits (Center-aligned mode selection) */
#define  TIM_CR1_CMS_0                       ((uint16_t)0x0020)            /*!< Bit 0 */
#define  TIM_CR1_CMS_1                       ((uint16_t)0x0040)            /*!< Bit 1 */

#define  TIM_CR1_ARPE                        ((uint16_t)0x0080)            /*!< Auto-reload preload enable */

#define  TIM_CR1_CKD                         ((uint16_t)0x0300)            /*!< CKD[1:0] bits (clock division) */
#define  TIM_CR1_CKD_0                       ((uint16_t)0x0100)            /*!< Bit 0 */
#define  TIM_CR1_CKD_1                       ((uint16_t)0x0200)            /*!< Bit 1 */


#define  TIM_DIER_UIE                        ((uint16_t)0x0001)            /*!< Update interrupt enable */
#define  TIM_SR_UIF                          ((uint16_t)0x0001)            /*!< Update interrupt Flag */

#define  TIM1_BRK_IRQn                       24   /*!< TIM1 Break Interrupt                                 */
#define  TIM1_UP_IRQn                        25   /*!< TIM1 Update Interrupt                                */
#define  TIM1_TRG_COM_IRQn                   26   /*!< TIM1 Trigger and Commutation Interrupt               */
#define  TIM1_CC_IRQn                        27   /*!< TIM1 Capture Compare Interrupt                       */


/*******************  Bit definition for TIM_EGR register  ********************/
#define  TIM_EGR_UG                          ((uint16_t)0x0001)            /*!< Update Generation */
#define  TIM_EGR_CC1G                        ((uint16_t)0x0002)            /*!< Capture/Compare 1 Generation */
#define  TIM_EGR_CC2G                        ((uint16_t)0x0004)            /*!< Capture/Compare 2 Generation */
#define  TIM_EGR_CC3G                        ((uint16_t)0x0008)            /*!< Capture/Compare 3 Generation */
#define  TIM_EGR_CC4G                        ((uint16_t)0x0010)            /*!< Capture/Compare 4 Generation */
#define  TIM_EGR_COMG                        ((uint16_t)0x0020)            /*!< Capture/Compare Control Update Generation */
#define  TIM_EGR_TG                          ((uint16_t)0x0040)            /*!< Trigger Generation */
#define  TIM_EGR_BG                          ((uint16_t)0x0080)            /*!< Break Generation */




/*****************  Bit definition for SysTick_CTRL register  *****************/
#define  SysTick_CTRL_ENABLE                 ((uint32_t)0x00000001)        /*!< Counter enable */
#define  SysTick_CTRL_TICKINT                ((uint32_t)0x00000002)        /*!< Counting down to 0 pends the SysTick handler */
#define  SysTick_CTRL_CLKSOURCE              ((uint32_t)0x00000004)        /*!< Clock source */
#define  SysTick_CTRL_COUNTFLAG              ((uint32_t)0x00010000)        /*!< Count Flag */





// ============================================
// Указатели на периферию
// ============================================
#define GPIOA                ((GPIO_TypeDef *) GPIOA_BASE)
#define GPIOB                ((GPIO_TypeDef *) GPIOB_BASE)
#define GPIOC                ((GPIO_TypeDef *) GPIOC_BASE)
#define GPIOD                ((GPIO_TypeDef *) GPIOD_BASE)
#define GPIOE                ((GPIO_TypeDef *) GPIOE_BASE)
#define GPIOF                ((GPIO_TypeDef *) GPIOF_BASE)
#define GPIOG                ((GPIO_TypeDef *) GPIOG_BASE)

#define USART1               ((USART_TypeDef *) USART1_BASE)
#define USART2               ((USART_TypeDef *) USART2_BASE)
#define USART3               ((USART_TypeDef *) USART3_BASE)

#define RCC                  ((RCC_TypeDef *) RCC_BASE)
#define FLASH                ((FLASH_TypeDef *) FLASH_R_BASE)

#define I2C1                 ((I2C_TypeDef *) I2C1_BASE)
#define I2C2                 ((I2C_TypeDef *) I2C2_BASE)

#define SysTick              ((SysTick_Type *) SysTick_BASE)

#define TIM1                 ((TIM_TypeDef *) TIM1_BASE)

#define NVIC                 ((NVIC_Type *) NVIC_BASE)



// ============================================
// GPIO_CRL Константы (для пинов 6-7)
// ============================================

// Пин 6 (PB6/I2C_SCL): биты [27:24] в CRL
#define GPIO_CRL_MODE6_0      ((uint32_t)0x01000000)  /* MODE6[0]: Bit 24  */
#define GPIO_CRL_MODE6_1      ((uint32_t)0x02000000)  /* MODE6[1]: Bit 25  */
#define GPIO_CRL_CNF6_0       ((uint32_t)0x04000000)  /*!< CNF6[0]: Bit 26 */
#define GPIO_CRL_CNF6_1       ((uint32_t)0x08000000)  /*!< CNF6[1]: Bit 27 */

// Комбинированные маски для пина 6
#define GPIO_CRL_MODE6        (GPIO_CRL_MODE6_1 | GPIO_CRL_MODE6_0)  // 0x03000000
#define GPIO_CRL_CNF6         (GPIO_CRL_CNF6_1 | GPIO_CRL_CNF6_0)    // 0x0C000000
#define GPIO_CRL_PIN6         (GPIO_CRL_CNF6 | GPIO_CRL_MODE6)       // 0x0F000000


// Пин 7 (PB7/I2C1_SDA): биты [31:28] в CRL
#define GPIO_CRL_MODE7_0      ((uint32_t)0x10000000)  /*!< MODE7[0]: Bit 28 */
#define GPIO_CRL_MODE7_1      ((uint32_t)0x20000000)  /* MODE7[1]: Bit 29 */
#define GPIO_CRL_CNF7_0       ((uint32_t)0x40000000)  /*!< CNF7[0]: Bit 30 */
#define GPIO_CRL_CNF7_1       ((uint32_t)0x80000000)  /* CNF7[1]: Bit 31 */


// Комбинированные маски для пина 7
#define GPIO_CRL_MODE7        (GPIO_CRL_MODE7_1 | GPIO_CRL_MODE7_0)  /* 0x30000000 */
#define GPIO_CRL_CNF7         (GPIO_CRL_CNF7_1 | GPIO_CRL_CNF7_0)    /* 0xC0000000 */
#define GPIO_CRL_PIN7         (GPIO_CRL_CNF7 | GPIO_CRL_MODE7)       /*!0xF0000000 */


// GPIO_CRH register - для пинов 8-15

#define GPIO_CRH_MODE9_0      ((uint32_t)0x00000010)  
#define GPIO_CRH_MODE9_1      ((uint32_t)0x00000020)  
#define GPIO_CRH_CNF9_0       ((uint32_t)0x00000040)  
#define GPIO_CRH_CNF9_1       ((uint32_t)0x00000080)  

#define GPIO_CRH_MODE10_0     ((uint32_t)0x00000100)  
#define GPIO_CRH_MODE10_1     ((uint32_t)0x00000200)  
#define GPIO_CRH_CNF10_0      ((uint32_t)0x00000400)  
#define GPIO_CRH_CNF10_1      ((uint32_t)0x00000800)  

#define  GPIO_CRH_MODE15_0    ((uint32_t)0x10000000)  
#define  GPIO_CRH_MODE15_1    ((uint32_t)0x20000000)  
#define  GPIO_CRH_CNF15_0     ((uint32_t)0x40000000)  
#define  GPIO_CRH_CNF15_1     ((uint32_t)0x80000000)  


// Комбинированные маски для пина 9
#define GPIO_CRH_MODE9        (GPIO_CRH_MODE9_1 | GPIO_CRH_MODE9_0)  /*!< 0x30 - MODE9[1:0] */
#define GPIO_CRH_CNF9         (GPIO_CRH_CNF9_1 | GPIO_CRH_CNF9_0)    /*!< 0xC0 - CNF9[1:0] */
#define GPIO_CRH_PIN9         (GPIO_CRH_CNF9 | GPIO_CRH_MODE9)       /*!< 0xF0 - все 4 бита для пина 9 */

// Комбинированные маски для пина 10
#define GPIO_CRH_MODE10       (GPIO_CRH_MODE10_1 | GPIO_CRH_MODE10_0) /*!< 0x300 - MODE10[1:0] */
#define GPIO_CRH_CNF10        (GPIO_CRH_CNF10_1 | GPIO_CRH_CNF10_0)   /*!< 0xC00 - CNF10[1:0] */
#define GPIO_CRH_PIN10        (GPIO_CRH_CNF10 | GPIO_CRH_MODE10)      /*!< 0xF00 - все 4 бита для пина 10 */

// Комбинированные маски для пина 15
#define GPIO_CRH_MODE15       (GPIO_CRH_MODE15_1 | GPIO_CRH_MODE15_0)  /*!< 0x30000000 - MODE15[1:0] */
#define GPIO_CRH_CNF15        (GPIO_CRH_CNF15_1 | GPIO_CRH_CNF15_0)    /*!< 0xC0000000 - CNF15[1:0] */
#define GPIO_CRH_PIN15        (GPIO_CRH_CNF15 | GPIO_CRH_MODE15)       /*!< 0xF0000000 - все 4 бита для пина 15 */




// Значения для MODE битов [1:0]
#define GPIO_MODE_INPUT       ((uint32_t)0x00)  /*!< Input mode */
#define GPIO_MODE_OUTPUT_10MHZ ((uint32_t)0x01) /*!< Output mode, max speed 10 MHz */
#define GPIO_MODE_OUTPUT_2MHZ  ((uint32_t)0x02) /*!< Output mode, max speed 2 MHz */
#define GPIO_MODE_OUTPUT_50MHZ ((uint32_t)0x03) /*!< Output mode, max speed 50 MHz */

// Значения для CNF битов в режиме Output [1:0]
#define GPIO_CNF_OUTPUT_PP    ((uint32_t)0x00)  /*!< General purpose output push-pull */
#define GPIO_CNF_OUTPUT_OD    ((uint32_t)0x01)  /*!< General purpose output open-drain */
#define GPIO_CNF_AF_PP        ((uint32_t)0x02)  /*!< Alternate function output push-pull */
#define GPIO_CNF_AF_OD        ((uint32_t)0x03)  /*!< Alternate function output open-drain */

// Значения для CNF битов в режиме Input [1:0]
#define GPIO_CNF_INPUT_ANALOG ((uint32_t)0x00)  /*!< Analog input */
#define GPIO_CNF_INPUT_FLOATING ((uint32_t)0x01) /*!< Floating input */
#define GPIO_CNF_INPUT_PU_PD  ((uint32_t)0x02)  /*!< Input with pull-up/pull-down */

// GPIO Pin Numbers
#define GPIO_PIN_0            ((uint16_t)0x0001)  /*!< Pin 0 selected */
#define GPIO_PIN_1            ((uint16_t)0x0002)  /*!< Pin 1 selected */
#define GPIO_PIN_2            ((uint16_t)0x0004)  /*!< Pin 2 selected */
#define GPIO_PIN_3            ((uint16_t)0x0008)  /*!< Pin 3 selected */
#define GPIO_PIN_4            ((uint16_t)0x0010)  /*!< Pin 4 selected */
#define GPIO_PIN_5            ((uint16_t)0x0020)  /*!< Pin 5 selected */
#define GPIO_PIN_6            ((uint16_t)0x0040)  /*!< Pin 6 selected */
#define GPIO_PIN_7            ((uint16_t)0x0080)  /*!< Pin 7 selected */
#define GPIO_PIN_8            ((uint16_t)0x0100)  /*!< Pin 8 selected */
#define GPIO_PIN_9            ((uint16_t)0x0200)  /*!< Pin 9 selected */
#define GPIO_PIN_10           ((uint16_t)0x0400)  /*!< Pin 10 selected */
#define GPIO_PIN_11           ((uint16_t)0x0800)  /*!< Pin 11 selected */
#define GPIO_PIN_12           ((uint16_t)0x1000)  /*!< Pin 12 selected */
#define GPIO_PIN_13           ((uint16_t)0x2000)  /*!< Pin 13 selected */
#define GPIO_PIN_14           ((uint16_t)0x4000)  /*!< Pin 14 selected */
#define GPIO_PIN_15           ((uint16_t)0x8000)  /*!< Pin 15 selected */
#define GPIO_PIN_All          ((uint16_t)0xFFFF)  /*!< All pins selected */

// ============================================
// RCC Константы
// ============================================

// RCC APB2 peripheral clock enable register (RCC_APB2ENR)
#define RCC_APB2ENR_AFIOEN    ((uint32_t)0x00000001)  /*!< Alternate function I/O clock enable */
#define RCC_APB2ENR_IOPAEN    ((uint32_t)0x00000004)  /*!< I/O port A clock enable */
#define RCC_APB2ENR_IOPBEN    ((uint32_t)0x00000008)  /*!< I/O port B clock enable */
#define RCC_APB2ENR_IOPCEN    ((uint32_t)0x00000010)  /*!< I/O port C clock enable */
#define RCC_APB2ENR_IOPDEN    ((uint32_t)0x00000020)  /*!< I/O port D clock enable */
#define RCC_APB2ENR_IOPEEN    ((uint32_t)0x00000040)  /*!< I/O port E clock enable */
#define RCC_APB2ENR_IOPFEN    ((uint32_t)0x00000080)  /*!< I/O port F clock enable */
#define RCC_APB2ENR_IOPGEN    ((uint32_t)0x00000100)  /*!< I/O port G clock enable */
#define RCC_APB2ENR_ADC1EN    ((uint32_t)0x00000200)  /*!< ADC1 clock enable */
#define RCC_APB2ENR_ADC2EN    ((uint32_t)0x00000400)  /*!< ADC2 clock enable */
#define RCC_APB2ENR_TIM1EN    ((uint32_t)0x00000800)  /*!< TIM1 clock enable */
#define RCC_APB2ENR_SPI1EN    ((uint32_t)0x00001000)  /*!< SPI1 clock enable */
#define RCC_APB2ENR_TIM8EN    ((uint32_t)0x00002000)  /*!< TIM8 clock enable */
#define RCC_APB2ENR_USART1EN  ((uint32_t)0x00004000)  /*!< USART1 clock enable */
#define RCC_APB2ENR_ADC3EN    ((uint32_t)0x00008000)  /*!< ADC3 clock enable */
#define RCC_APB2ENR_TIM9EN    ((uint32_t)0x00080000)  /*!< TIM9 clock enable */
#define RCC_APB2ENR_TIM10EN   ((uint32_t)0x00100000)  /*!< TIM10 clock enable */
#define RCC_APB2ENR_TIM11EN   ((uint32_t)0x00200000)  /*!< TIM11 clock enable */

// RCC APB1 peripheral clock enable register (RCC_APB1ENR)
#define RCC_APB1ENR_TIM2EN    ((uint32_t)0x00000001)  /*!< TIM2 clock enable */
#define RCC_APB1ENR_TIM3EN    ((uint32_t)0x00000002)  /*!< TIM3 clock enable */
#define RCC_APB1ENR_TIM4EN    ((uint32_t)0x00000004)  /*!< TIM4 clock enable */
#define RCC_APB1ENR_TIM5EN    ((uint32_t)0x00000008)  /*!< TIM5 clock enable */
#define RCC_APB1ENR_TIM6EN    ((uint32_t)0x00000010)  /*!< TIM6 clock enable */
#define RCC_APB1ENR_TIM7EN    ((uint32_t)0x00000020)  /*!< TIM7 clock enable */
#define RCC_APB1ENR_TIM12EN   ((uint32_t)0x00000040)  /*!< TIM12 clock enable */
#define RCC_APB1ENR_TIM13EN   ((uint32_t)0x00000080)  /*!< TIM13 clock enable */
#define RCC_APB1ENR_TIM14EN   ((uint32_t)0x00000100)  /*!< TIM14 clock enable */
#define RCC_APB1ENR_WWDGEN    ((uint32_t)0x00000800)  /*!< Window Watchdog clock enable */
#define RCC_APB1ENR_SPI2EN    ((uint32_t)0x00004000)  /*!< SPI2 clock enable */
#define RCC_APB1ENR_SPI3EN    ((uint32_t)0x00008000)  /*!< SPI3 clock enable */
#define RCC_APB1ENR_USART2EN  ((uint32_t)0x00020000)  /*!< USART2 clock enable */
#define RCC_APB1ENR_USART3EN  ((uint32_t)0x00040000)  /*!< USART3 clock enable */
#define RCC_APB1ENR_UART4EN   ((uint32_t)0x00080000)  /*!< UART4 clock enable */
#define RCC_APB1ENR_UART5EN   ((uint32_t)0x00100000)  /*!< UART5 clock enable */
#define RCC_APB1ENR_I2C1EN    ((uint32_t)0x00200000)  /*!< I2C1 clock enable */
#define RCC_APB1ENR_I2C2EN    ((uint32_t)0x00400000)  /*!< I2C2 clock enable */
#define RCC_APB1ENR_USBEN     ((uint32_t)0x00800000)  /*!< USB clock enable */
#define RCC_APB1ENR_CAN1EN    ((uint32_t)0x02000000)  /*!< CAN1 clock enable */
#define RCC_APB1ENR_CAN2EN    ((uint32_t)0x04000000)  /*!< CAN2 clock enable */
#define RCC_APB1ENR_BKPEN     ((uint32_t)0x08000000)  /*!< Backup interface clock enable */
#define RCC_APB1ENR_PWREN     ((uint32_t)0x10000000)  /*!< Power interface clock enable */
#define RCC_APB1ENR_DACEN     ((uint32_t)0x20000000)  /*!< DAC clock enable */

// ============================================
// USART Константы
// ============================================

// USART Status register (USART_SR)
#define USART_SR_PE           ((uint16_t)0x0001)  /*!< Parity Error */
#define USART_SR_FE           ((uint16_t)0x0002)  /*!< Framing Error */
#define USART_SR_NE           ((uint16_t)0x0004)  /*!< Noise Error Flag */
#define USART_SR_ORE          ((uint16_t)0x0008)  /*!< Overrun Error */
#define USART_SR_IDLE         ((uint16_t)0x0010)  /*!< IDLE line detected */
#define USART_SR_RXNE         ((uint16_t)0x0020)  /*!< Read Data Register Not Empty */
#define USART_SR_TC           ((uint16_t)0x0040)  /*!< Transmission Complete */
#define USART_SR_TXE          ((uint16_t)0x0080)  /*!< Transmit Data Register Empty */
#define USART_SR_LBD          ((uint16_t)0x0100)  /*!< LIN Break Detection Flag */
#define USART_SR_CTS          ((uint16_t)0x0200)  /*!< CTS Flag */

// USART Control register 1 (USART_CR1)
#define USART_CR1_SBK         ((uint16_t)0x0001)  /*!< Send Break */
#define USART_CR1_RWU         ((uint16_t)0x0002)  /*!< Receiver Wakeup */
#define USART_CR1_RE          ((uint16_t)0x0004)  /*!< Receiver Enable */
#define USART_CR1_TE          ((uint16_t)0x0008)  /*!< Transmitter Enable */
#define USART_CR1_IDLEIE      ((uint16_t)0x0010)  /*!< IDLE Interrupt Enable */
#define USART_CR1_RXNEIE      ((uint16_t)0x0020)  /*!< RXNE Interrupt Enable */
#define USART_CR1_TCIE        ((uint16_t)0x0040)  /*!< Transmission Complete Interrupt Enable */
#define USART_CR1_TXEIE       ((uint16_t)0x0080)  /*!< TXE Interrupt Enable */
#define USART_CR1_PEIE        ((uint16_t)0x0100)  /*!< PE Interrupt Enable */
#define USART_CR1_PS          ((uint16_t)0x0200)  /*!< Parity Selection */
#define USART_CR1_PCE         ((uint16_t)0x0400)  /*!< Parity Control Enable */
#define USART_CR1_WAKE        ((uint16_t)0x0800)  /*!< Wakeup method */
#define USART_CR1_M           ((uint16_t)0x1000)  /*!< Word Length */
#define USART_CR1_UE          ((uint16_t)0x2000)  /*!< USART Enable */

// USART Control register 2 (USART_CR2)
#define USART_CR2_ADD         ((uint16_t)0x000F)  /*!< Address of the USART node */
#define USART_CR2_LBDL        ((uint16_t)0x0020)  /*!< LIN Break Detection Length */
#define USART_CR2_LBDIE       ((uint16_t)0x0040)  /*!< LIN Break Detection Interrupt Enable */
#define USART_CR2_LBCL        ((uint16_t)0x0100)  /*!< Last Bit Clock pulse */
#define USART_CR2_CPHA        ((uint16_t)0x0200)  /*!< Clock Phase */
#define USART_CR2_CPOL        ((uint16_t)0x0400)  /*!< Clock Polarity */
#define USART_CR2_CLKEN       ((uint16_t)0x0800)  /*!< Clock Enable */
#define USART_CR2_STOP        ((uint16_t)0x3000)  /*!< STOP bits */
#define USART_CR2_STOP_0      ((uint16_t)0x1000)  /*!< Bit 12 */
#define USART_CR2_STOP_1      ((uint16_t)0x2000)  /*!< Bit 13 */
#define USART_CR2_LINEN       ((uint16_t)0x4000)  /*!< LIN mode enable */

// ============================================
// I2C Константы (для работы с MCP9808)
// ============================================

// I2C Control register 1 (I2C_CR1)
#define I2C_CR1_PE            ((uint16_t)0x0001)  /*!< Peripheral Enable */
#define I2C_CR1_SMBUS         ((uint16_t)0x0002)  /*!< SMBus Mode */
#define I2C_CR1_SMBTYPE       ((uint16_t)0x0008)  /*!< SMBus Type */
#define I2C_CR1_ENARP         ((uint16_t)0x0010)  /*!< ARP Enable */
#define I2C_CR1_ENPEC         ((uint16_t)0x0020)  /*!< PEC Enable */
#define I2C_CR1_ENGC          ((uint16_t)0x0040)  /*!< General Call Enable */
#define I2C_CR1_NOSTRETCH     ((uint16_t)0x0080)  /*!< Clock Stretching Disable */
#define I2C_CR1_START         ((uint16_t)0x0100)  /*!< Start Generation */
#define I2C_CR1_STOP          ((uint16_t)0x0200)  /*!< Stop Generation */
#define I2C_CR1_ACK           ((uint16_t)0x0400)  /*!< Acknowledge Enable */
#define I2C_CR1_POS           ((uint16_t)0x0800)  /*!< Acknowledge/PEC Position */
#define I2C_CR1_PEC           ((uint16_t)0x1000)  /*!< Packet Error Checking */
#define I2C_CR1_ALERT         ((uint16_t)0x2000)  /*!< SMBus Alert */
#define I2C_CR1_SWRST         ((uint16_t)0x8000)  /*!< Software Reset */


/*******************  Bit definition for I2C_SR1 register  ********************/
#define  I2C_SR1_SB                          ((uint16_t)0x0001)            /*!< Start Bit (Master mode) */
#define  I2C_SR1_ADDR                        ((uint16_t)0x0002)            /*!< Address sent (master mode)/matched (slave mode) */
#define  I2C_SR1_BTF                         ((uint16_t)0x0004)            /*!< Byte Transfer Finished */
#define  I2C_SR1_ADD10                       ((uint16_t)0x0008)            /*!< 10-bit header sent (Master mode) */
#define  I2C_SR1_STOPF                       ((uint16_t)0x0010)            /*!< Stop detection (Slave mode) */
#define  I2C_SR1_RXNE                        ((uint16_t)0x0040)            /*!< Data Register not Empty (receivers) */
#define  I2C_SR1_TXE                         ((uint16_t)0x0080)            /*!< Data Register Empty (transmitters) */
#define  I2C_SR1_BERR                        ((uint16_t)0x0100)            /*!< Bus Error */
#define  I2C_SR1_ARLO                        ((uint16_t)0x0200)            /*!< Arbitration Lost (master mode) */
#define  I2C_SR1_AF                          ((uint16_t)0x0400)            /*!< Acknowledge Failure */
#define  I2C_SR1_OVR                         ((uint16_t)0x0800)            /*!< Overrun/Underrun */
#define  I2C_SR1_PECERR                      ((uint16_t)0x1000)            /*!< PEC Error in reception */
#define  I2C_SR1_TIMEOUT                     ((uint16_t)0x4000)            /*!< Timeout or Tlow Error */
#define  I2C_SR1_SMBALERT                    ((uint16_t)0x8000)            /*!< SMBus Alert */

/*******************  Bit definition for I2C_SR2 register  ********************/
#define  I2C_SR2_MSL                         ((uint16_t)0x0001)            /*!< Master/Slave */
#define  I2C_SR2_BUSY                        ((uint16_t)0x0002)            /*!< Bus Busy */
#define  I2C_SR2_TRA                         ((uint16_t)0x0004)            /*!< Transmitter/Receiver */
#define  I2C_SR2_GENCALL                     ((uint16_t)0x0010)            /*!< General Call Address (Slave mode) */
#define  I2C_SR2_SMBDEFAULT                  ((uint16_t)0x0020)            /*!< SMBus Device Default Address (Slave mode) */
#define  I2C_SR2_SMBHOST                     ((uint16_t)0x0040)            /*!< SMBus Host Header (Slave mode) */
#define  I2C_SR2_DUALF                       ((uint16_t)0x0080)            /*!< Dual Flag (Slave mode) */
#define  I2C_SR2_PEC                         ((uint16_t)0xFF00)            /*!< Packet Error Checking Register */



/*******************  Bit definition for FLASH_ACR register  ******************/
#define  FLASH_ACR_LATENCY                   ((uint8_t)0x03)               /*!< LATENCY[1:0] bits (Latency) */
#define  FLASH_ACR_LATENCY_0                 ((uint8_t)0x00)               /*!< 00b */
#define  FLASH_ACR_LATENCY_1                 ((uint8_t)0x01)               /*!< 01b */
#define  FLASH_ACR_LATENCY_2                 ((uint8_t)0x02)               /*!< 10b */

#define  FLASH_ACR_HLFCYA                    ((uint8_t)0x08)               /*!< Flash Half Cycle Access Enable */
#define  FLASH_ACR_PRFTBE                    ((uint8_t)0x10)               /*!< Prefetch Buffer Enable */
#define  FLASH_ACR_PRFTBS                    ((uint8_t)0x20)               /*!< Prefetch Buffer Status */



// Clock Control register (RCC_CR)
#define RCC_CR_HSION    ((uint32_t)0x00000001)  // HSI oscillator enable
#define RCC_CR_HSIRDY   ((uint32_t)0x00000002)  // HSI oscillator ready
#define RCC_CR_HSEON    ((uint32_t)0x00010000)  // HSE oscillator enable
#define RCC_CR_HSERDY   ((uint32_t)0x00020000)  // HSE oscillator ready
#define RCC_CR_HSEBYP   ((uint32_t)0x00040000)  // HSE oscillator bypass
#define RCC_CR_CSSON    ((uint32_t)0x00080000)  // Clock security system enable
#define RCC_CR_PLLON    ((uint32_t)0x01000000)  // PLL enable
#define RCC_CR_PLLRDY   ((uint32_t)0x02000000)  // PLL ready


#define  RCC_CFGR_SW                         ((uint32_t)0x00000003)        /*!< SW[1:0] bits (System clock Switch) */

#define  RCC_CFGR_SWS                        ((uint32_t)0x0000000C)        /*!< SWS[1:0] bits (System Clock Switch Status) */


// RCC Configuration Register (CFGR) bits
#define RCC_CFGR_SW_HSI     ((uint32_t)0x00000000)  // HSI as system clock
#define RCC_CFGR_SW_HSE     ((uint32_t)0x00000001)  // HSE as system clock
#define RCC_CFGR_SW_PLL     ((uint32_t)0x00000002)  // PLL as system clock

#define RCC_CFGR_SWS_HSI    ((uint32_t)0x00000000)  // HSI selected
#define RCC_CFGR_SWS_HSE    ((uint32_t)0x00000004)  // HSE selected
#define RCC_CFGR_SWS_PLL    ((uint32_t)0x00000008)  // PLL selected

/*!< PLLMUL configuration */
#define  RCC_CFGR_PLLMUL                     ((uint32_t)0x003C0000)        /*!< PLLMUL[3:0] bits (PLL multiplication factor) */
#define  RCC_CFGR_PLLMULL_0                  ((uint32_t)0x00040000)        /*!< Bit 0 */
#define  RCC_CFGR_PLLMULL_1                  ((uint32_t)0x00080000)        /*!< Bit 1 */
#define  RCC_CFGR_PLLMULL_2                  ((uint32_t)0x00100000)        /*!< Bit 2 */
#define  RCC_CFGR_PLLMULL_3                  ((uint32_t)0x00200000)        /*!< Bit 3 */


// PLL multiplication factors
#define RCC_CFGR_PLLMUL2    ((uint32_t)0x00000000)  // PLL input clock * 2
#define RCC_CFGR_PLLMUL3    ((uint32_t)0x00040000)  // PLL input clock * 3
#define RCC_CFGR_PLLMUL4    ((uint32_t)0x00080000)  // PLL input clock * 4
#define RCC_CFGR_PLLMUL5    ((uint32_t)0x000C0000)  // PLL input clock * 5
#define RCC_CFGR_PLLMUL6    ((uint32_t)0x00100000)  // PLL input clock * 6
#define RCC_CFGR_PLLMUL7    ((uint32_t)0x00140000)  // PLL input clock * 7
#define RCC_CFGR_PLLMUL8    ((uint32_t)0x00180000)  // PLL input clock * 8
#define RCC_CFGR_PLLMUL9    ((uint32_t)0x001C0000)  // PLL input clock * 9
#define RCC_CFGR_PLLMUL10   ((uint32_t)0x00200000)  // PLL input clock * 10
#define RCC_CFGR_PLLMUL11   ((uint32_t)0x00240000)  // PLL input clock * 11
#define RCC_CFGR_PLLMUL12   ((uint32_t)0x00280000)  // PLL input clock * 12
#define RCC_CFGR_PLLMUL13   ((uint32_t)0x002C0000)  // PLL input clock * 13
#define RCC_CFGR_PLLMUL14   ((uint32_t)0x00300000)  // PLL input clock * 14
#define RCC_CFGR_PLLMUL15   ((uint32_t)0x00340000)  // PLL input clock * 15
#define RCC_CFGR_PLLMUL16   ((uint32_t)0x00380000)  // PLL input clock * 16

// PLL source
#define RCC_CFGR_PLLSRC      ((uint32_t)0x00010000)  // PLL entry clock source
#define RCC_CFGR_PLLSRC_HSE  ((uint32_t)0x00010000)  // HSE clock 
#define RCC_CFGR_PLLXTPRE    ((uint32_t)0x00020000)  // PLL external prescaler


// AHB prescaler (HPRE) - биты [7:4]
#define RCC_CFGR_HPRE_DIV1  ((uint32_t)0x00000000)  // AHB prescaler = 1 (72 MHz)
#define RCC_CFGR_HPRE_DIV2  ((uint32_t)0x00000080)  // AHB prescaler = 2
#define RCC_CFGR_HPRE_DIV4  ((uint32_t)0x00000090)  // AHB prescaler = 4
#define RCC_CFGR_HPRE_DIV8  ((uint32_t)0x000000A0)  // AHB prescaler = 8
#define RCC_CFGR_HPRE_DIV16 ((uint32_t)0x000000B0)  // AHB prescaler = 16

// APB1 prescaler (PPRE1) - биты [10:8]
#define RCC_CFGR_PPRE1_DIV1  ((uint32_t)0x00000000)  // APB1 prescaler = 1
#define RCC_CFGR_PPRE1_DIV2  ((uint32_t)0x00000400)  // APB1 prescaler = 2 (36 MHz)
#define RCC_CFGR_PPRE1_DIV4  ((uint32_t)0x00000500)  // APB1 prescaler = 4
#define RCC_CFGR_PPRE1_DIV8  ((uint32_t)0x00000600)  // APB1 prescaler = 8
#define RCC_CFGR_PPRE1_DIV16 ((uint32_t)0x00000700)  // APB1 prescaler = 16

// APB2 prescaler (PPRE2) - биты [13:11] 
#define RCC_CFGR_PPRE2_DIV1  ((uint32_t)0x00000000)  // APB2 prescaler = 1 (72 MHz)
#define RCC_CFGR_PPRE2_DIV2  ((uint32_t)0x00002000)  // APB2 prescaler = 2
#define RCC_CFGR_PPRE2_DIV4  ((uint32_t)0x00002800)  // APB2 prescaler = 4
#define RCC_CFGR_PPRE2_DIV8  ((uint32_t)0x00003000)  // APB2 prescaler = 8
#define RCC_CFGR_PPRE2_DIV16 ((uint32_t)0x00003800)  // APB2 prescaler = 16




#endif /* __APM32E103_H */
