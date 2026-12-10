if(CONFIG_LPPS)
  target_sources(app PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/input_processor_lpps_deadzone.c)
endif()
