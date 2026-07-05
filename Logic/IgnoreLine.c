#include "../Header/Env_parse.h"


bool IgnoreLine(const char *RawData)
{
    int i = -1;
    while (*(RawData + ++i) == ' ')
    {
        // if (*(RawData + i) == ' ' )
        //     continue;
    }
    if (*(RawData + i) == '\n' || *(RawData + i) == '#' || *(RawData + i) == '\t')
    {
        return false;
    }
    return true;
}