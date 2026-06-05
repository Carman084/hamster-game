#include "event.h"

#include <stdio.h>
#include <stdlib.h>


int isEventHappened() {
    int chance = rand() % PERCENTS;
    return chance < EVENT_CHANCE;
}

void applyFoundDonut(Hamster* hamster) {
    if (hamster)
        applyBoost(hamster);
}

void applyTired(Hamster* hamster) {
    if (hamster) {
        if (hamster->energy > EVENT_ENERGY)
            hamster->energy -= EVENT_ENERGY;
        else
            hamster->energy = 0;
    }
}

void applySlipped(Hamster* hamster) {
    if (hamster) {
        if (hamster->position > EVENT_POSITION)
            hamster->position -= EVENT_POSITION;
        else
            hamster->position = 0;
    }
}

void applyFanSupport(Hamster* hamster) {
    if (hamster)
        applyDonation(hamster);
}

void applyFellAsleep(Hamster* hamster) {
    if (hamster)
        hamster->sleepTicks = SLEEP_TICKS;
}


int countRacingHamsters(Hamster** hamsters, int count) {
    int racingCount = 0;
    if (hamsters) {
        for (int i = 0; i < count; i++) {
            if (hamsters[i] != NULL && !hamsters[i]->place)
                racingCount++;
        }
    }
    return racingCount;
}

Hamster* getRandomRacingHamster(Hamster** hamsters, int count) {
    Hamster* hamster = NULL;
    int racingCount = countRacingHamsters(hamsters, count);
    int current = 0;
    if (hamsters && racingCount > 0) {
        int target = rand() % racingCount;
        for (int i = 0; i < count && !hamster; i++) {
            if (hamsters[i] && !hamsters[i]->place) {
                if (current == target)
                    hamster = hamsters[i];
                current++;
            }
        }
    }
    return hamster;
}

void setEventMessage(EventMessage* message, RaceEvent event, Hamster* hamster) {
    if (message && hamster)
        snprintf(message->text, EVENT_MESSAGE_LENGTH, event.message, hamster->name);
}

EventMessage* createEventMessage() {
    EventMessage* message = (EventMessage*)malloc(sizeof(EventMessage));
    if (message) {
        message->text[0] = '\0';
        message->ticks = 0;
    }
    return message;
}

void destroyEventMessage(EventMessage* message) {
    if (message)
        free(message);
}

int tryRandomEvent(RaceEvents* events, Hamster** hamsters, int count, EventMessage* message) {
    int happened = 0;
    if (events && message && isEventHappened()) {
        Hamster* hamster = getRandomRacingHamster(hamsters, count);
        if (hamster) {
            int eventIndex = rand() % events->count;
            events->items[eventIndex].action(hamster);
            setEventMessage(message, events->items[eventIndex], hamster);
            happened = 1;
        }
    }
    return happened;
}

RaceEvents* createRaceEvents() {
    RaceEvents* events = (RaceEvents*)malloc(sizeof(RaceEvents));
    if (events) {
        events->items[FOUND_DONUT_EVENT].message = "%s found a donut and rushed forward!";
        events->items[FOUND_DONUT_EVENT].action = applyFoundDonut;
        events->items[TIRED_EVENT].message = "%s got tired and lost energy.";
        events->items[TIRED_EVENT].action = applyTired;
        events->items[SLIPPED_EVENT].message = "%s slipped on the track!";
        events->items[SLIPPED_EVENT].action = applySlipped;
        events->items[FAN_SUPPORT_EVENT].message = "Fans supported %s with a tiny donut fund!";
        events->items[FAN_SUPPORT_EVENT].action = applyFanSupport;
        events->items[FELL_ASLEEP_EVENT].message = "%s fell asleep right on the track!";
        events->items[FELL_ASLEEP_EVENT].action = applyFellAsleep;
        events->count = COUNT_EVENTS;
    }
    return events;
}

void destroyRaceEvents(RaceEvents* events) {
    if (events)
        free(events);
}