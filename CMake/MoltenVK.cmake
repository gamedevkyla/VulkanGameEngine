include(FetchContent)

FetchContent_Declare(
    MoltenVK
    GIT_REPOSITORY https://github.com/KhronosGroup/MoltenVK
    GIT_TAG v1.4.1
)

FetchContent_MakeAvailable(MoltenVK)
