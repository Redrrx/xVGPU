// Fill each vertex with four known 32-bit words.
uint32_t *fetch_data(void) {
    uint32_t *data=malloc(65536*4*sizeof(*data));
    if (!data) die("cannot allocate vertex words");
    for (uint32_t i=0;i<65536;i++) {
        uint32_t key=(probe_page<<16)|i;
        data[i*4]=key;
        data[i*4+1]=~key;
        data[i*4+2]=key*65537u;
        data[i*4+3]=key*0x9e3779b9u;
    }
    return data;
}
