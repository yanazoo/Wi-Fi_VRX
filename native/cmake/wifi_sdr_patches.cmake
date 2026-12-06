# Kepyur's own changes to wifi-sdr (patches/wifi-sdr/*.patch, in name order), applied to the submodule's checkout
# before it is built: an adapter id kepyur needs ahead of the submodule's branch. A patch already in place is
# skipped, so a reconfigure (or a submodule bump that took the change upstream) is fine.
#   include(wifi_sdr_patches.cmake); kepyur_patch_wifi_sdr(<repo root>)
function(kepyur_patch_wifi_sdr root)
  set(dir ${root}/third_party/wifi-sdr)
  file(GLOB patches ${root}/patches/wifi-sdr/*.patch)
  list(SORT patches)
  find_program(KP_GIT git REQUIRED)
  foreach(p IN LISTS patches)
    execute_process(COMMAND ${KP_GIT} apply --reverse --check ${p} WORKING_DIRECTORY ${dir}
                    RESULT_VARIABLE applied OUTPUT_QUIET ERROR_QUIET)
    if(applied EQUAL 0)
      continue()
    endif()
    execute_process(COMMAND ${KP_GIT} apply ${p} WORKING_DIRECTORY ${dir} RESULT_VARIABLE rc ERROR_VARIABLE err)
    if(NOT rc EQUAL 0)
      message(FATAL_ERROR "wifi-sdr: ${p} does not apply (update or drop it after a submodule bump):\n${err}")
    endif()
    message(STATUS "wifi-sdr: applied ${p}")
  endforeach()
endfunction()
