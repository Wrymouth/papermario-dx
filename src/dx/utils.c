#include "dx/utils.h"

MSG_BIN dx_ascii_char_to_msg(char in) {
    switch (in) {
        case '\0': return MSG_CHAR_READ_END;
        case ' ': case '\t': return MSG_CHAR_READ_SPACE;
        case '\n': return MSG_CHAR_READ_ENDL;
        default:
            if (in < 0x20) {
                return MSG_CHAR_NOTE;
            }
            return in - 0x20;
    }
}

MSG_PTR dx_string_to_msg(MSG_PTR msg, const char* str) {
    while (*str) {
        *msg++ = dx_ascii_char_to_msg(*str++);
    }

    *msg = MSG_CHAR_READ_END;
    return msg;
}

const char* dx_storyprogress_to_string(s32 storyProgressByte)
{
    switch (storyProgressByte) {
    #define X(name, value) case STORY_##name: return #name;
        STORY_PROGRESS_LIST
    #undef X
    default:
        return "NEVER";
    }
}
