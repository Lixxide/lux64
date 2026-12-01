extern handle_syscall
global syscall_hndl

syscall_hndl:
    call handle_syscall
    ret
