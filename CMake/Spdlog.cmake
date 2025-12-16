include(FetchContent)

FetchContent_Declare(
    SpdLog
    GIT_REPOSITORY https://github.com/gabime/spdlog
    GIT_TAG v1.15.3
)

FetchContent_MakeAvailable(SpdLog)
