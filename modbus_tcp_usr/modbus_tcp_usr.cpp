#include "modbus_tcp_usr.h"

struct WriteBitsParam {
    int coilAddr;
    int status;

    WriteBitsParam(int _coilAddr, int _status)
    : coilAddr(_coilAddr), status(_status) {}
};

struct WriteRegsParam {
    int addr;
    int nb;
    uint16_t *data;

    WriteRegsParam(int _addr, int _nb, uint16_t *_data)
    : addr(_addr), nb(_nb), data(_data) {}
};

modbus_mapping_t *mb_mapping = nullptr;
modbus_t *ctx = nullptr;
int tcpSta = MODBUS_TCP_STA_UNKNOW;
std::mutex mutex;
std::queue<WriteBitsParam> wBitsParam;
std::queue<WriteRegsParam> wRegsParam;


int getModbusMapPtr(modbus_mapping_t *&_mb_mapping)
{
    if (mb_mapping == nullptr) {
        printf("Modbus内存正在初始化\n");
        return -1;
    }

    _mb_mapping = mb_mapping;
    
    return 0;
}

int getModbusTcpSta()
{
    return tcpSta;
}

int writeModbusProcess()
{
    if (!wBitsParam.empty()) {
        WriteBitsParam param = wBitsParam.front();
        wBitsParam.pop();
        writeModbusBit(param.coilAddr, param.status);
    }

    if (!wRegsParam.empty()) {
        WriteRegsParam param = wRegsParam.front();
        wRegsParam.pop();
        writeModbusReg(param.addr, param.nb, param.data);
        delete[] param.data;
    }

    return 0;
}


void modbusProcess()
{
    mb_mapping = modbus_mapping_new(MODBUS_BITS_NB, MODBUS_INPUT_BITS_NB, 
        MODBUS_REGISTERS_NB, MODBUS_INPUT_REGISTERS_NB);
    
    if (mb_mapping == nullptr) {
        printf("Modbus内存初始化失败\n");
        return;
    }

#ifdef DBG_UI
    printf("启动调试UI，关闭Modbus连接\n");
    return;
#endif // DBG_UI

    ctx = modbus_new_tcp("192.168.2.123", MODBUS_TCP_IP_SRV_PORT);
    modbus_set_response_timeout(ctx, 1, 0); // 1秒超时
    modbus_set_slave(ctx, 1);
    // modbus_set_debug(ctx, 1); //开启调试信息

    while (1) {
        int ret = modbus_connect(ctx);
        if (ret < 0) {
            printf("[code:%d] %s\n", ret, modbus_strerror(errno));
            Sleep(1000);
            continue;
        }

        // 试读一次数据，检查是否连接正常
        ret = modbus_read_input_bits(ctx, 0x0000, 1, mb_mapping->tab_input_bits);
        if (ret < 0) {
            tcpSta = MODBUS_TCP_STA_NO_CONNECT;
            printf("[code:%d] 连接超时\n", ret);
            continue;
        }

        tcpSta = MODBUS_TCP_STA_SUCCESS;
        printf("[code:%d] 已连接\n", ret);


        for (;;) {
            
            // 测试极限响应速度
            // static uint8_t sta[16] = {0};
            // for (int i = 0; i < 16; i++) {
            //     sta[i] = !sta[i];
            // }
            // modbus_write_bits(ctx, 23, 16, sta);
            // continue;
            
            int rc; 
            Sleep(MODBUS_RATE_MS);
            mutex.lock();
            rc = modbus_read_input_bits(ctx, 0x0000, MODBUS_READ_INPUT_BITS, mb_mapping->tab_input_bits);
            mutex.unlock();

            Sleep(MODBUS_RATE_MS);
            mutex.lock();
            rc = modbus_read_bits(ctx, 0x0000, MODBUS_READ_BITS, mb_mapping->tab_bits);
            mutex.unlock();

            Sleep(MODBUS_RATE_MS);
            mutex.lock();
            rc = modbus_read_registers(ctx, 0x0000, MODBUS_READ_REG, mb_mapping->tab_registers);
            mutex.unlock();

            Sleep(MODBUS_RATE_MS);
            mutex.lock();
            rc = modbus_read_input_registers(ctx, 0x0000, MODBUS_READ_INPUT_REG, mb_mapping->tab_input_registers);
            mutex.unlock();

            Sleep(MODBUS_RATE_MS);
            writeModbusProcess();

            if (rc < 0) {
                tcpSta = MODBUS_TCP_STA_FAILE;
                printf("[code:%d] 已断开，%s\n", rc, modbus_strerror(errno));
                break;
            }
        }
    }
    
    modbus_mapping_free(mb_mapping);
    modbus_close(ctx);
    modbus_free(ctx);
}

#define QUEUE_MAX_NUM (8)
int writeModbusBitNonBlock(int coilAddr, int status)
{
    if (wBitsParam.size() >= QUEUE_MAX_NUM) {
        printf("写入线圈队列满(长度%d), 无法入队\n", QUEUE_MAX_NUM);
        return -1;
    }
    wBitsParam.push(WriteBitsParam(coilAddr, status));
    return 0;
}

int writeModbusBit(int coilAddr, int status)
{
    if (ctx == nullptr) {
        printf("通信未建立连接\n");
        return -1;
    }
    mutex.lock();
    int ret = modbus_write_bit(ctx, coilAddr, status);
    mutex.unlock();

    if (ret < 0) {
        printf("[code:%d] 写入线圈[0x%04X]=%d 失败，%s\n", coilAddr, status, ret, modbus_strerror(errno));
    } else {
        printf("写入线圈[0x%04X]=%d\n", coilAddr, status);
    }
    return ret;
}

int writeModbusRegNonBlock(int addr, int nb, uint16_t *data)
{
    if (wRegsParam.size() >= QUEUE_MAX_NUM) {
        printf("写入寄存器队列满(长度%d), 无法入队\n", QUEUE_MAX_NUM);
        return -1;
    }
    uint16_t *_data = new uint16_t[nb];
    memcpy(_data, data, nb * sizeof(uint16_t));
    wRegsParam.push(WriteRegsParam(addr, nb, _data));
}

int writeModbusReg(int addr, int nb, uint16_t *data)
{
    if (ctx == nullptr) {
        printf("通信未建立连接\n");
        return -1;
    }

    mutex.lock();
    int ret = modbus_write_registers(ctx, addr, nb, data);
    mutex.unlock();

    if (ret < 0) {
        printf("[code:%d] 写入寄存器[0x%04X]*%d 失败，%s\n", addr, nb, ret, modbus_strerror(errno));
    } else {
        printf("从[0x%04X]写入%d个值:", addr, nb);
        for (int i = 0; i < nb; i++) {
            printf("0x%04X ", data[i]);
        }
    }
    printf("\n");
    return ret;
}



void test()
{
    uint8_t *tab_bit;
    uint16_t *tab_reg;
    modbus_t *ctx;
    int i;
    int nb_points;
    double elapsed;
    uint32_t start;
    uint32_t end;
    uint32_t bytes;
    uint32_t rate;
    int rc;
    int n_loop = 10;
    int use_backend;

    /* Allocate and initialize the memory to store the status */
    tab_bit = (uint8_t *) malloc(MODBUS_MAX_READ_BITS * sizeof(uint8_t));
    memset(tab_bit, 0, MODBUS_MAX_READ_BITS * sizeof(uint8_t));

    /* Allocate and initialize the memory to store the registers */
    tab_reg = (uint16_t *) malloc(MODBUS_MAX_READ_REGISTERS * sizeof(uint16_t));
    memset(tab_reg, 0, MODBUS_MAX_READ_REGISTERS * sizeof(uint16_t));


    ctx = modbus_new_tcp("192.168.2.123", 502);

    if (modbus_connect(ctx) == -1) {
        printf("Connection failed: %s\n", modbus_strerror(errno));
        modbus_free(ctx);
        return;
    }
    printf("已连接\n");

    
    modbus_set_debug(ctx, 1); //开启调试信息

    printf("READ BITS\n\n");

    rc = modbus_read_bits(ctx, 0x001B, 1, tab_bit);

    // uint8_t ioSta[15] = {0};
    // ioSta[0] = 1;
    // ioSta[1] = 1;
    // ioSta[2] = 1;
    // ioSta[3] = 1;
    // rc = modbus_write_bits(ctx, 0x001B, 10, ioSta);

    uint8_t ioSta = 1;
    rc = modbus_write_bit(ctx, 0x001B, ioSta);

    while (true) {
        Sleep(1000);

        ioSta = !ioSta;
        rc = modbus_write_bit(ctx, 0x001B, ioSta);
    }
}
