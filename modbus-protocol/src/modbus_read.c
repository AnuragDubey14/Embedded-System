#include <modbus/modbus.h>
#include <stdio.h>
#include <unistd.h>

int main() {
modbus_t *ctx = modbus_new_rtu("/dev/ttyUSB0", 9600, 'N', 8, 1);
modbus_set_slave(ctx, 1);

if (modbus_connect(ctx) == -1) {
    perror("RTU connect failed");
    modbus_free(ctx);
    return -1; 
}
modbus_set_debug(ctx, TRUE);

    uint16_t regs[10];
    while(modbus_connect(ctx)!=-1){
        int rc = modbus_read_registers(ctx, 0, 10, regs);
        if (rc == -1) {
            perror("Read failed");
        } else {
            for (int i = 0; i < rc; i++) {
                printf("reg[%d] = %d\n", i, regs[i]);
            }
        }
        sleep(10);   
    }
    // uint32_t sec, usec;
    // modbus_get_response_timeout(ctx,&sec,&usec); // it will fill the timeout values in the address of the variables in sec and usec 
    // printf("RESPONSE TIMEOUT OF RELAY-->>");
    // printf("%d,%d\n",sec,usec);
    modbus_close(ctx);
    modbus_free(ctx);
    return 0;
}