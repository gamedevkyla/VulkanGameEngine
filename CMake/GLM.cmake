include(FetchContent)

FetchContent_Declare(
    GLM
    GIT_REPOSITORY https://github.com/g-truc/glm
    GIT_TAG 1.0.2
)

FetchContent_MakeAvailable(GLM)
