# 两轮自平衡小车 STM32 软件工程

> 主控：STM32F103C8T6 · 驱动：DRV8701E ×2 · 电池：12V 锂电组 · IMU：MPU6050 · 姿态：互补滤波 · 控制：直立环+速度环

## 工程结构

```
freescale-balance-car/
├── Core/Inc, Core/Src   # STM32CubeMX 生成（待配置）
├── User/
│   ├── bsp/             # 板级驱动：电机/编码器/IMU/串口
│   ├── algorithm/       # 算法：互补滤波/PID
│   └── control/         # 主控制逻辑
└── docs/                # 文档
```

## 快速开始

1. 用 STM32CubeMX 新建工程，按《02-STM32引脚分配.md》配置外设：
   - 时钟 72MHz（HSE + PLL）
   - TIM1 CH1(PA8)/CH4(PA11)：PWM 输出（电机调速）
   - TIM2(PA0/PA1)、TIM3(PA6/PA7)：编码器接口模式
   - I2C1(PB6/PB7)：MPU6050
   - USART1(PA9/PA10)：调试串口（VOFA+）
   - TIM4：5ms 控制中断
2. 生成工程到本目录，把 `User/` 加入编译路径
3. 逐个填充各 `.c` 文件中的 `TODO:`（HAL 调用）
4. 先点灯 → PWM → 编码器 → I2C → 串口 → 滤波 → PID

## 引脚速查

| 功能 | 引脚 | 说明 |
|------|------|------|
| 左编码器 AB | PA0/PA1 | TIM2 编码器模式 |
| 右编码器 AB | PA6/PA7 | TIM3 编码器模式 |
| 左电机 EN(PWM) | PA8 | TIM1_CH1（L-EN） |
| 右电机 EN(PWM) | PA11 | TIM1_CH4（R-EN） |
| 左/右电机方向 | PB0/PB1 | L-DIR / R-DIR |
| NSLEEP | PB8 | 驱动使能（两路共用） |
| 调试串口 | PA9/PA10 | UART1（VOFA+）|
| IMU I2C | PB6/PB7 | I2C1（MPU6050）|

## 控制逻辑

- **周期**：5ms（TIM4 中断触发 `Control_Task`）
- **直立环**（PD）：`Kp*angle + Kd*gyro_rate`
- **速度环**（PI）：`PI(speed_target - speed)`
- **输出**：`PWM = 直立环 - 速度环`
- **保护**：`|angle| > 45°` 停电机

## 详细文档

- 软件架构与驱动：`../学习笔记/07-软件架构与底层驱动.md`
- 引脚分配：`../学习笔记/02-STM32引脚分配.md`
