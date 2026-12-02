load(
    "@rules_cc//cc:defs.bzl",
    "cc_binary",
    "cc_library"
    
)
load("//bazel:cc_proto_library.bzl", "cc_proto_library")

cc_binary(
    name = "main",
    srcs = ["main.cpp"],
    # We define the visibilty explicitly,
    # so it can be accessed from other packages.
    # https://bazel.build/concepts/visibility
    visibility = ["//visibility:public"],
    deps = [
        "@abseil-cpp//absl/log:check",
        "@abseil-cpp//absl/log:log",
    ],
)