#ifndef OPENESL_LINK_H
#define OPENESL_LINK_H
#include "esl.h"
/* Logical BLE bridge; platform maps these calls to a characteristic write,
   notification enablement, disconnect, and serialized application task. */
typedef bool (*esl_notify_fn)(void *ctx,uint16_t peer,const uint8_t *data,uint8_t length);
typedef struct {
    esl core; esl_notify_fn notify; void *notify_ctx;
    uint32_t generation, display_owner;
    uint16_t peer; bool connected, subscribed;
    esl_reply queued;
} esl_link;
void esl_link_init(esl_link *link,esl_hal hal,esl_notify_fn notify,void *ctx);
bool esl_link_connect(esl_link *link,uint16_t peer);
void esl_link_subscribe(esl_link *link,uint16_t peer,bool enabled);
void esl_link_disconnect(esl_link *link,uint16_t peer);
bool esl_link_write(esl_link *link,uint16_t peer,const uint8_t *data,size_t n,uint32_t uptime);
void esl_link_poll(esl_link *link,uint32_t uptime);
void esl_link_display_done(esl_link *link,esl_status status,const esl_battery *battery,uint32_t uptime);
#endif
