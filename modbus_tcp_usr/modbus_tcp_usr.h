#ifndef MODBUS_TCP_USR_H
#define MODBUS_TCP_USR_H


#include <stdio.h>
#ifndef _MSC_VER
#include <sys/time.h>
#include <unistd.h>
#endif
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <mutex>
#include <vector>
#include <queue>
#include <algorithm>

#include "3rdparty/libmodbus/src/modbus.h"


// #define DBG_UI  // 仅调试UI

#define MODBUS_RATE_MS (50)
#define UI_RATE_MS     (100)

#define MODBUS_BITS_NB              (0x01FF) // 输出线圈(uint8_t)个数
#define MODBUS_INPUT_BITS_NB        (0x01FF) // 输入线圈(uint8_t)个数
#define MODBUS_REGISTERS_NB         (0x01FF) // 保持寄存器(uint16_t)个数
#define MODBUS_INPUT_REGISTERS_NB   (0x01FF) // 输入寄存器(uint16_t)个数

// 一次读取地址个数
#define MODBUS_READ_INPUT_BITS       (100)
#define MODBUS_READ_BITS             (100)
#define MODBUS_READ_INPUT_REG        (100)
#define MODBUS_READ_REG              (10)

#define MODBUS_TCP_IP_SRV_PORT      (502)    // 端口号
#define MODBUS_STRING_ADDRESS_LENGTH (4)     // 字符串地址占用长度 (字节数 = 长度 * 2)

enum MODBUS_TCP_STA : int {
    MODBUS_TCP_STA_UNKNOW,
    MODBUS_TCP_STA_FAILE,
    MODBUS_TCP_STA_SUCCESS,
    MODBUS_TCP_STA_NO_CONNECT,
};

void test();
void modbusProcess();
int getModbusMapPtr(modbus_mapping_t *&_mb_mapping);
int getModbusTcpSta();

int writeModbusBitNonBlock(int coilAddr, int status); // 非阻塞函数
int writeModbusBit(int coilAddr, int status);  // 阻塞函数
int writeModbusRegNonBlock(int addr, int nb, uint16_t *data);
int writeModbusReg(int addr, int nb, uint16_t *data); // 阻塞函数

#endif // MODBUS_TCP_USR_H
