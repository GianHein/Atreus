file(GLOB old_pdbs "${DIR}/${NAME}-*.pdb")
foreach(pdb IN LISTS old_pdbs)
  execute_process(COMMAND ${CMAKE_COMMAND} -E rm -f "${pdb}")
endforeach()