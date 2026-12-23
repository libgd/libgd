LIST(APPEND TESTS_FILES
	bug00307
	neuquant_palette_input
	neuquant_palette_order
	php_bug_72512
	transparent_preserved
)

IF(JPEG_FOUND)
LIST(APPEND TESTS_FILES
	php_bug_67325
)
ENDIF(JPEG_FOUND)

ADD_GD_TESTS()
