#ifndef GRASS_PAINT_PROTOCOL_H
#define GRASS_PAINT_PROTOCOL_H


#ifdef __cplusplus
extern "C" {
#endif

int P_closedev(void);
int P_errordev(const char *message);
int P_flushdev(void);
int P_get(char *buffer, int count);
double P_getf(void);
int P_geti(void);
int P_gets(char *string);
int P_opcode(int opcode);
int P_opendev(char *device, char *argv[], char *command);
int P_readdev(void *buffer, int count);
int P_internal_send(const void *buffer, int count);
int P_sendf(double value);
int P_sendi(int value);
int P_sends(char *string);
int P_transparent(int enabled);
int P_writedev(const void *buffer, int count);

#ifdef __cplusplus
}
#endif

#endif
