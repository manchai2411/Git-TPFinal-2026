#include "settings.h"

static Settings settings = {
    'X',
    '.',
    50,
    0
};

Settings *getSettings(void)
{
    return &settings;
}