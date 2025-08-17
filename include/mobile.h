#ifndef MOBILE_H
#define MOBILE_H

#ifdef __cplusplus
extern "C" {
#endif

void send_mobile_notification(const char* type, float value);
void check_mobile_connection(void);

#ifdef __cplusplus
}
#endif

#endif // MOBILE_H

