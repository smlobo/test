@IntArray = constant [4 x i32] [
    i32 2,
    i32 4,
    i32 6,
    i32 8
]

define i32 @loopSum(ptr %someArray, i32 %n) {
entry:
    ; %index.0 = i32 0
    ; %sum.0 = i32 0
    br label %loopBegin

loopBegin:
    %index.1 = phi i32 [0, %entry], [%index.2, %loopBody]
    %sum.1 = phi i32 [0, %entry], [%sum.2, %loopBody]
    %done = icmp sgt i32 %index.1, %n
    br i1 %done, label %loopEnd, label %loopBody

loopBody:
    %arrayPtr = getelementptr [4 x i32], ptr %someArray, i32 0, i32 %index.1
    %arrayVal = load i32, ptr %arrayPtr
    %sum.2 = add i32 %sum.1, %arrayVal
    %index.2 = add i32 %index.1, 1
    br label %loopBegin

loopEnd:
    ret i32 %sum.1
}