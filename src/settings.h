#ifndef SETTINGS_H
#define SETTINGS_H

typedef struct Settings {
    char symbolAlive;
    char symbolDead;
    int density;
    int toroidal;
} Settings;

Settings *getSettings(void);

#endif