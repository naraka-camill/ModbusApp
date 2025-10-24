#include "modbus_poll.h"
#include "ui_modbus_poll.h"

int test();
int modbusProcess();

modbusPoll::modbusPoll(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::modbusPoll)
{
    ui->setupUi(this);

    modbusPollProcess = new std::thread(modbusProcess);
    modbusPollProcess->detach();
}

modbusPoll::~modbusPoll()
{
    delete ui;
}

int modbusProcess()
{
    modbus_mapping_t *mb_mapping = modbus_mapping_new(MODBUS_BITS_NB, MODBUS_INPUT_BITS_NB, 
        MODBUS_REGISTERS_NB, MODBUS_INPUT_REGISTERS_NB);
    
    if (mb_mapping == nullptr) {
        printf("Modbus内存初始化失败");
    }
    modbus_t *ctx = modbus_new_tcp("192.168.2.123", MODBUS_TCP_IP_SRV_PORT);
    modbus_set_debug(ctx, 1); //开启调试信息

    while (1) {
        int ret = modbus_connect(ctx);
        if (ret == -1) {
            Sleep(1000);
            continue;
        }

        printf("已连接\n");

        for (;;) {
            Sleep(200);
            int rc = modbus_read_bits(ctx, 0x001B, 8, mb_mapping->tab_bits);
            if (rc < 0) {
                printf("已断开\n");
                printf("%s\n", modbus_strerror(errno));
                break;
            }
        }
    }
    
    modbus_mapping_free(mb_mapping);
    modbus_close(ctx);
    modbus_free(ctx);
}

int test()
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
        return -1;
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

    return 0;
}
