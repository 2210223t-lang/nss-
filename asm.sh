clang++ mmu/mmu_essentials.cpp mmu/mmu.cpp driver/token.cpp driver/front.cpp debug/log.cpp debug/ast_dump.cpp \
        execute.cpp driver/assemble.cpp cross/read.cpp cross/write.cpp cross/print_legend.cpp driver/middleend.cpp\
    -Iheader -o assemble
