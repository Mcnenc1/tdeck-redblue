#include "core/MeshNet.h"
#include "core/Lora.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

namespace MeshNet {

struct Chan { char name[16]; uint16_t hash; };

static uint16_t s_id = 0;
static char     s_name[16] = "node";
static bool     s_repeater = false;
static uint32_t s_tx = 0, s_rxValid = 0;
static uint16_t s_msgId = 1;

static Chan s_ch[MAX_CH]; static int s_nch = 0; static int s_active = 0;
static Node s_node[MAX_NODE]; static int s_nnode = 0;

static Msg s_msgs[MAX_CH][MSG_RING];
static int s_head[MAX_CH] = {0}, s_cnt[MAX_CH] = {0};

static uint32_t s_seen[32]; static uint8_t s_seenHead = 0;
static int      s_seenRx = 0;

static uint16_t hashName(const char* s) {
    uint16_t h = 0x1505;
    while (*s) h = (uint16_t)(h * 33 + (uint8_t)*s++);
    return h ? h : 1;
}
static bool seenBefore(uint32_t key) {
    for (int i=0;i<32;i++) if (s_seen[i]==key) return true;
    s_seen[s_seenHead]=key; s_seenHead=(s_seenHead+1)&31; return false;
}
static int chanIndexByHash(uint16_t h){ for(int i=0;i<s_nch;i++) if(s_ch[i].hash==h) return i; return -1; }

static void pushMsg(int ch, uint16_t src, const char* text, int8_t rssi, bool mine) {
    int idx = (s_head[ch] + s_cnt[ch]) % MSG_RING;
    if (s_cnt[ch] == MSG_RING) s_head[ch] = (s_head[ch]+1) % MSG_RING; else s_cnt[ch]++;
    Msg& m = s_msgs[ch][idx];
    m.src = src; m.rssi = rssi; m.mine = mine; m.t = millis();
    strncpy(m.text, text, sizeof(m.text)-1); m.text[sizeof(m.text)-1]=0;
}

static Node* upsertNode(uint16_t id, int8_t rssi, uint8_t hops) {
    for (int i=0;i<s_nnode;i++) if (s_node[i].id==id) {
        s_node[i].rssi=rssi; s_node[i].hops=hops; s_node[i].lastHeard=millis(); return &s_node[i];
    }
    if (s_nnode>=MAX_NODE) return nullptr;
    Node& n = s_node[s_nnode++];
    n.id=id; n.rssi=rssi; n.hops=hops; n.lastHeard=millis();
    snprintf(n.name,sizeof(n.name),"%04X",id); n.lat=n.lon=0; n.hasPos=false;
    return &n;
}

static void relay(const char* type, uint16_t src, uint16_t mid, int hop, uint16_t chash, const char* payload) {
    if (!s_repeater || hop >= MAX_HOP) return;
    char out[120];
    snprintf(out,sizeof(out),"MCX|%s|%u|%u|%d|%u|%s", type, src, mid, hop+1, chash, payload);
    Lora::send(out); s_tx++;
}

static void processRx(const char* raw) {
    if (strncmp(raw,"MCX|",4)) return;
    char buf[128]; strncpy(buf,raw,sizeof(buf)-1); buf[sizeof(buf)-1]=0;
    char* save=nullptr;
    char* p  = strtok_r(buf,"|",&save);          // "MCX"
    char* ty = strtok_r(nullptr,"|",&save);
    char* sp = strtok_r(nullptr,"|",&save);
    char* mp = strtok_r(nullptr,"|",&save);
    char* hp = strtok_r(nullptr,"|",&save);
    char* cp = strtok_r(nullptr,"|",&save);
    char* pl = strtok_r(nullptr,"",&save);       // rest = payload
    if (!ty||!sp||!mp||!hp||!cp) return;
    uint16_t src=(uint16_t)atoi(sp), mid=(uint16_t)atoi(mp), chash=(uint16_t)atoi(cp);
    int hop=atoi(hp);
    if (src==s_id) return;                         // our own echo
    uint32_t key=((uint32_t)src<<16)|mid;
    if (seenBefore(key)) return;                   // dedup
    s_rxValid++;
    int8_t rssi=(int8_t)Lora::lastPacketRssi();
    Node* n=upsertNode(src,rssi,(uint8_t)hop);

    if (ty[0]=='A') {                              // advert: name;lat;lon
        if (pl && n) {
            char pb[64]; strncpy(pb,pl,sizeof(pb)-1); pb[sizeof(pb)-1]=0;
            char* s2=nullptr;
            char* nm=strtok_r(pb,";",&s2);
            char* la=strtok_r(nullptr,";",&s2);
            char* lo=strtok_r(nullptr,";",&s2);
            if (nm){ strncpy(n->name,nm,sizeof(n->name)-1); n->name[sizeof(n->name)-1]=0; }
            if (la&&lo){ n->lat=atof(la); n->lon=atof(lo); n->hasPos=(n->lat!=0||n->lon!=0); }
        }
    } else if (ty[0]=='M') {                       // channel message
        int ci=chanIndexByHash(chash);
        if (ci>=0 && pl) pushMsg(ci,src,pl,rssi,false);
    }
    relay(ty, src, mid, hop, chash, pl?pl:"");
}

void begin(const char* myName) {
    randomSeed(micros());
    s_id = (uint16_t)random(1,0xFFFE);
    strncpy(s_name,myName,sizeof(s_name)-1); s_name[sizeof(s_name)-1]=0;
    if (s_nch==0) addChannel("public");
    s_active=0;
    Lora::begin();
}

void tick() {
    Lora::poll();
    if (Lora::rxCount()!=s_seenRx){ s_seenRx=Lora::rxCount(); processRx(Lora::lastRx()); }

    static uint32_t lastAd=0;
    if (millis()-lastAd>30000){ lastAd=millis();
        char out[96];
        snprintf(out,sizeof(out),"MCX|A|%u|%u|0|0|%s;0;0", s_id, s_msgId++, s_name);
        Lora::send(out); s_tx++;
    }
    for (int i=0;i<s_nnode;i++)                    // expire stale nodes (10 min)
        if (millis()-s_node[i].lastHeard>600000){ s_node[i]=s_node[--s_nnode]; i--; }
}

int  channelCount(){ return s_nch; }
const char* channelName(int i){ return (i>=0&&i<s_nch)?s_ch[i].name:""; }
int  addChannel(const char* name){
    if (s_nch>=MAX_CH||!name||!name[0]) return -1;
    for(int i=0;i<s_nch;i++) if(!strcmp(s_ch[i].name,name)) return i;
    strncpy(s_ch[s_nch].name,name,sizeof(s_ch[s_nch].name)-1);
    s_ch[s_nch].name[sizeof(s_ch[s_nch].name)-1]=0;
    s_ch[s_nch].hash=hashName(s_ch[s_nch].name);
    return s_nch++;
}
void setActiveChannel(int i){ if(i>=0&&i<s_nch) s_active=i; }
int  activeChannel(){ return s_active; }

bool sendText(const char* text){
    if(!text||!text[0]) return false;
    char out[120];
    uint16_t mid=s_msgId++;
    snprintf(out,sizeof(out),"MCX|M|%u|%u|0|%u|%s", s_id, mid, s_ch[s_active].hash, text);
    bool ok=Lora::send(out); if(ok) s_tx++;
    pushMsg(s_active,s_id,text,0,true);
    return ok;
}
int  msgCount(){ return s_cnt[s_active]; }
const Msg& msg(int i){ int idx=(s_head[s_active]+i)%MSG_RING; return s_msgs[s_active][idx]; }

int  nodeCount(){ return s_nnode; }
const Node& node(int i){ return s_node[i]; }

uint16_t myId(){ return s_id; }
const char* myName(){ return s_name; }
void setRepeater(bool on){ s_repeater=on; }
bool repeater(){ return s_repeater; }
uint32_t txCount(){ return s_tx; }
uint32_t rxValid(){ return s_rxValid; }

} // namespace MeshNet
