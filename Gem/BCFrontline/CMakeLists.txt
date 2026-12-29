# BC Frontline gameplay gem.
o3de_gem_setup("BCFrontline")

ly_add_target(
    NAME BCFrontline MODULE
    NAMESPACE Gem
    FILES_CMAKE
        bcfrontline_files.cmake
    INCLUDE_DIRECTORIES
        PUBLIC
            Include
    BUILD_DEPENDENCIES
        PRIVATE
            AZ::AzCore
            AZ::AzFramework
            AZ::AzGameFramework
)

ly_create_alias(NAME BCFrontline.Clients NAMESPACE Gem TARGETS Gem::BCFrontline)
ly_create_alias(NAME BCFrontline.Servers NAMESPACE Gem TARGETS Gem::BCFrontline)
ly_create_alias(NAME BCFrontline.Unified NAMESPACE Gem TARGETS Gem::BCFrontline)
