# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "C:/Users/mucute-qwq/VSCodeProjects/coral/build/_deps/xclang-src")
  file(MAKE_DIRECTORY "C:/Users/mucute-qwq/VSCodeProjects/coral/build/_deps/xclang-src")
endif()
file(MAKE_DIRECTORY
  "C:/Users/mucute-qwq/VSCodeProjects/coral/build/_deps/xclang-build"
  "C:/Users/mucute-qwq/VSCodeProjects/coral/build/_deps/xclang-subbuild/xclang-populate-prefix"
  "C:/Users/mucute-qwq/VSCodeProjects/coral/build/_deps/xclang-subbuild/xclang-populate-prefix/tmp"
  "C:/Users/mucute-qwq/VSCodeProjects/coral/build/_deps/xclang-subbuild/xclang-populate-prefix/src/xclang-populate-stamp"
  "C:/Users/mucute-qwq/VSCodeProjects/coral/build/_deps/xclang-subbuild/xclang-populate-prefix/src"
  "C:/Users/mucute-qwq/VSCodeProjects/coral/build/_deps/xclang-subbuild/xclang-populate-prefix/src/xclang-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "C:/Users/mucute-qwq/VSCodeProjects/coral/build/_deps/xclang-subbuild/xclang-populate-prefix/src/xclang-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "C:/Users/mucute-qwq/VSCodeProjects/coral/build/_deps/xclang-subbuild/xclang-populate-prefix/src/xclang-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
