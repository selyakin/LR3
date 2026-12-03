file(GLOB_RECURSE counters "${PROFILE_DIR}/*.gcda")
if(counters)
    file(REMOVE ${counters})
endif()

