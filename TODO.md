# TODO

1. 参考 verif/tests/hello, 移植 verif/spike 测试到 tb/ 上执行

## 要点

1. verif/spike 是移植，主要的函数与文件不能修改
1. print的地址需要对齐的verif/tb 中的地址
1. tohost/fromhost 逻辑不可变更，地址需要变更
1. verif/spike/common/test_report.h 需要对齐，可以参考 verif/tests/的 sim_pass 写特定地址

## 目标

1. 类似 verif/tests/hello, 在 verif/spike/su中构建 tb 与 生成hex，加载执行
