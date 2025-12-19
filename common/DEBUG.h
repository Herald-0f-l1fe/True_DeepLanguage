#ifdef DEBUG
    #define ON_DEBUG(...) __VA_ARGS__
    #define PRP(point)                              \
        if (!point)                                 \
        printf(RED "NO VALID POINTER %p", point);   
#else
    #define ON_DEBUG(...)
    
#endif

