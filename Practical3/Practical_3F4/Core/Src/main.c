/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
//#define MAX_ITER 100

#define FIXED_SHIFT 16
#define FIXED_ONE   (1 << FIXED_SHIFT)

#define TO_FIXED(x) ((int32_t)((x) * FIXED_ONE))
#define TO_FLOAT(x) ((float)(x) / FIXED_ONE)

#define FIXED_MUL(a, b) ((int32_t)(((int64_t)(a) * (b)) >> FIXED_SHIFT))
#define FIXED_DIV(a, b) ((int32_t)(((int64_t)(a) << FIXED_SHIFT) / (b)))
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
//TODO: Define variables you think you might need
// - Performance timing variables (e.g execution time, throughput, pixels per second, clock cycles)
uint32_t execution_time = 0;
uint64_t checksum = 0;
float throughput = 0;
uint32_t elapsed_cycles = 0;
//initial width and height maybe or you might opt for an array??
uint16_t widths[]  = {320,960,1280,1600,1920};
uint16_t heights[] = {240,540,720,900,1080};
//int ITERATIONS[] = {100,250,500,750,1000};

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */
void DWT_Init(void);
void TIM2_Init(void);
//TODO: Define any function prototypes you might need such as the calculate Mandelbrot function among others
uint64_t calculate_mandelbrot_fixed_point_arithmetic(int width, int height, int max_iterations);
uint64_t calculate_mandelbrot_double(int width, int height, int max_iterations);
//uint64_t calculate_mandelbrot_float(int width, int height, int max_iterations);
/* USER CODE END PFP */
// Fixed-point constants using your SCALE macro
#define FP_2_5 ((int64_t)2.5 * SCALE)    // 2.5 * SCALE
#define FP_3_5 ((int64_t)3.5 * SCALE)    // 3.5 * SCALE
#define FP_1_0 (SCALE)                   // 1.0 * SCALE
#define FP_2_0 (2 * SCALE)               // 2.0 * SCALE
#define FP_4_0 (4 * SCALE)               // 4.0 * SCALE

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */

  /*DWT Cycle Counter Init*/
  DWT_Init();

  //TODO: Visual indicator: Turn on LED0 to signal processing start
  	  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
  	  int MAX_ITER = 100; //ITERATIONS[0]; //Hard Coded for 100 max Iterations

  	  int CurrentDims = 0; //Assume height and width are the same.

  	  //TIM2_Init();


  	  //TODO: Benchmark and Profile Performance
  	  uint32_t start_time = HAL_GetTick();
  	  //Start cycle count using more accurate DWT
  	  uint32_t start_cycles = DWT->CYCCNT;

  	  //Use timer 2
  	  //uint32_t start_cycles = TIM2->CNT;


  	  int num_pixels = widths[CurrentDims]*heights[CurrentDims];
  	  //Call the Mandelbrot Function and store the output in the checksum variable defined initially
  	  //widths[CurrentDims}
  	  //heights[CurrentDims]
  	  checksum = calculate_mandelbrot_fixed_point_arithmetic(200,300,MAX_ITER);

  	  //Record the end time
  	  uint32_t end_time = HAL_GetTick();
  	  //use more accurate DWT
  	  uint32_t end_cycles = DWT->CYCCNT;

  	  //Calculate the execution time
  	  execution_time = end_time - start_time;
  	  //Get number of cycles
	  elapsed_cycles = end_cycles - start_cycles;


  	  //Use Timer 2
  	  //uint32_t end_cycles = TIM2->CNT;


  	  //Calculate throughput
  	  float cpu_freq_hz = HAL_RCC_GetHCLKFreq();
  	  float seconds = (float)elapsed_cycles / cpu_freq_hz;

  	  // Pixels per second
  	  throughput = num_pixels / seconds;


  	  //TODO: Visual indicator: Turn on LED1 to signal processing start
  	  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);

  	  //TODO: Keep the LEDs ON for 2s
  	  HAL_Delay(400);

  	  //TODO: Turn OFF LEDs
  	  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
  	  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
  }
    /* USER CODE BEGIN 3 */


  /* USER CODE END 3 */
}



/**
  * @brief DWT Cycle Counter Configuration
  * @retval None
  */
void DWT_Init(void){
	// Enable DWT cycle counter
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;  // Enable DWT
	DWT->CYCCNT = 0;                                // Reset counter
	DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;            // Enable counter
}

void TIM2_Init(void){
	__HAL_RCC_TIM2_CLK_ENABLE();

	TIM2->PSC = 0;       // Prescaler = 0 → timer runs at CPU clock (48 MHz)
	TIM2->ARR = 0xFFFFFFFF; // Auto-reload = max
	TIM2->CR1 |= TIM_CR1_CEN; // Enable timer
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 15;
  RCC_OscInitStruct.PLL.PLLN = 144;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3
                          |GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7, GPIO_PIN_RESET);

  /*Configure GPIO pins : PB0 PB1 PB2 PB3
                           PB4 PB5 PB6 PB7 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3
                          |GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
//TODO: Function signatures you defined previously , implement them here
uint64_t calculate_mandelbrot_fixed_point_arithmetic(int width, int height, int max_iterations) {
    uint64_t mandelbrot_sum = 0;

    for (int y = 0; y < height; y++) {
        // y0 = (y / height) * 2.0 - 1.0
        int32_t y0 = ((int32_t)y * FP_2_0) / height - FP_1_0;

        for (int x = 0; x < width; x++) {
            // x0 = (x / width) * 3.5 - 2.5
            int32_t x0 = ((int32_t)x * FP_3_5) / width - FP_2_5;

            int32_t xi = 0;
            int32_t yi = 0;
            int iteration = 0;

            // Main iteration loop
            while (iteration < max_iterations) {
                // Calculate xi*xi + yi*yi in fixed-point
                // Use int64_t for intermediate calculations to prevent overflow
                int64_t xi_squared = ((int64_t)xi * xi) / SCALE;
                int64_t yi_squared = ((int64_t)yi * yi) / SCALE;

                // Check if xi^2 + yi^2 <= 4.0
                if (xi_squared + yi_squared > FP_4_0) {
                    break;
                }

                // temp = xi^2 - yi^2 + x0
                int32_t temp = (int32_t)(xi_squared - yi_squared) + x0;

                // yi = 2 * xi * yi + y0
                yi = (int32_t)(((int64_t)2 * xi * yi) / SCALE) + y0;

                // xi = temp
                xi = temp;

                iteration++;
            }

             mandelbrot_sum += iteration;
        }
    }

    return mandelbrot_sum;
}

uint64_t calculate_mandelbrot_double(int width, int height, int max_iterations){

    uint64_t mandelbrot_sum = 0;
  	//TODO: Complete the function implementation
    double Xo = 0;
    double Yo = 0;
    for (int y = 0; y<height; y++){
		for (int x = 0; x<width; x++){

			Xo = ((double)x/width) * 3.5 - 2.5;
			Yo = ((double)y/height) * 2.0 - 1.0;

			double Xi =0;
			double Yi = 0;
			int Iters = 0;
			while ( (Iters<max_iterations) && ( (Xi*Xi + Yi*Yi)<=4.0) ){
				double temp = Xi*Xi - Yi*Yi + Xo;
				Yi = 2 * Xi * Yi + Yo;
				Xi = temp;
				Iters++;
			}
			mandelbrot_sum+=Iters;
		}
    }

  	return mandelbrot_sum;

}

uint64_t calculate_mandelbrot_float(int width, int height, int max_iterations) {

    uint64_t mandelbrot_sum = 0;

    for (int y = 0; y < height; y++) {
        // Precompute Yo once per row
        float Yo = ((float)y / (float)height) * 2.0f - 1.0f;

        for (int x = 0; x < width; x++) {
            // Compute complex plane coordinate
            float Xo = ((float)x / (float)width) * 3.5f - 2.5f;

            float Xi = 0.0f;
            float Yi = 0.0f;
            int Iters = 0;

            while (Iters < max_iterations) {
                // Precompute squares
                float Xi2 = Xi * Xi;
                float Yi2 = Yi * Yi;

                // Escape check
                if ((Xi2 + Yi2) > 4.0f) break;

                // Mandelbrot iteration: z = z^2 + c
                float temp = Xi2 - Yi2 + Xo;
                Yi = 2.0f * Xi * Yi + Yo;
                Xi = temp;

                Iters++;
            }

            mandelbrot_sum += Iters;
        }
    }

    return mandelbrot_sum;
}


/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
