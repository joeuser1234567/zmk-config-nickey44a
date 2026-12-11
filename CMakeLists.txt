if(CONFIG_LPPS)
  target_sources(app PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/input_processor_lpps_deadzone.c)
  target_sources(app PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/input_processor_lpps_auto_mouse.c)
  target_sources(app PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/input_processor_lpps_acceleration.c)
endif()

if(CONFIG_SHIELD_NICKEY44A_R AND CONFIG_ZMK_BLE)
  target_sources(app PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/bt_profile_layers.c)
endif()
