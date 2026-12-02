load(
    "@rules_cc//cc:defs.bzl",
    "cc_binary",
)

cc_binary(
    name = "main",
    srcs = ["main.cpp"],
    # We define the visibilty explicitly,
    # so it can be accessed from other packages.
    # https://bazel.build/concepts/visibility
    visibility = ["//visibility:public"],
    deps = [
        "//src/lexer",
        "@abseil-cpp//absl/log:check",
        "@abseil-cpp//absl/log:log",
    ],
)
