# Former name of AOWISModelTargets.cmake, kept for existing consumers.
include("${CMAKE_CURRENT_LIST_DIR}/../AOWISModel/AOWISModelTargets.cmake")
if(NOT TARGET AOWIS::ServerModel)
    add_library(AOWIS::ServerModel ALIAS AOWIS::Model)
endif()
