# Compress repeated VGA cells. Bit 7 marks a repeated word, 0 ends the page.
def pack(screen):
    out=bytearray()
    words=[screen[i:i+2] for i in range(0,len(screen),2)]
    i=0
    while i<len(words):
        j=i+1
        while j<min(i+127,len(words)) and words[j]==words[i]:j+=1
        if j-i>=3:
            out.append(128+j-i)
            out.extend(words[i])
        else:
            while j<min(i+127,len(words)) and not words[j:j+3]==[words[j]]*3:j+=1
            out.append(j-i)
            out.extend(screen[i*2:j*2])
        i=j
    return out+b'\0'
