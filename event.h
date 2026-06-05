#ifndef EVENT_H
#define EVENT_H

#include "hamster.h"

typedef enum {
    EVENT_CHANCE = 2,
    EVENT_POSITION = 10,
    EVENT_ENERGY = 40,
    EVENT_MESSAGE_TICKS = 40,
    PERCENTS = 100,
    EVENT_MESSAGE_LENGTH = 128
} EventInfo;

typedef enum {
    FOUND_DONUT_EVENT,
    TIRED_EVENT,
    SLIPPED_EVENT,
    FAN_SUPPORT_EVENT,
    FELL_ASLEEP_EVENT,
    COUNT_EVENTS
} EventType;

typedef struct {
    char text[EVENT_MESSAGE_LENGTH];
    int ticks;
} EventMessage;

typedef void (*EventAction)(Hamster* hamster);

typedef struct {
    const char* message;
    EventAction action;
} RaceEvent;

typedef struct {
    RaceEvent items[COUNT_EVENTS];
    int count;
} RaceEvents;

int tryRandomEvent(RaceEvents* events, Hamster** hamsters, int count, EventMessage* message);
RaceEvents* createRaceEvents();
void destroyRaceEvents(RaceEvents* events);
EventMessage* createEventMessage();
void destroyEventMessage(EventMessage* message);

#endif // EVENT_H
