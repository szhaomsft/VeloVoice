# Core TTS engine library (static, platform-independent logic)
add_library(velovoice_core STATIC
    core/phoneme.cpp
    core/resonator.cpp
    core/glottal_source.cpp
    core/klatt.cpp
    core/formant_tables.cpp
    core/coarticulation.cpp
    core/text_normalizer.cpp
    core/symbol_table.cpp
    core/letter_to_phoneme.cpp
    core/lts_rules_en.cpp
    core/prosody.cpp
    core/audio_buffer.cpp
    core/tts_engine.cpp
    util/string_util.cpp
    util/log.cpp
)
target_include_directories(velovoice_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# SAPI5 COM DLL
add_library(VeloVoiceTTS SHARED
    sapi/sapi_engine.cpp
    sapi/sapi_token.cpp
    sapi/class_factory.cpp
    sapi/dllmain.cpp
    sapi/velovoicetts.def
)
target_link_libraries(VeloVoiceTTS PRIVATE velovoice_core ole32 oleaut32)
set_target_properties(VeloVoiceTTS PROPERTIES
    OUTPUT_NAME "VeloVoiceTTS"
    SUFFIX ".dll"
)
