static void* find_kallsyms_lookup_name(void) {
	/* use technique from https://lwn.net/ml/linux-kernel/20200221232746.6eb84111a0d385bed71613ff@kernel.org/ via https://lwn.net/Articles/813350/ */
	void* fun_plt = (void*)&sprint_symbol;
	void* start;
	int i;
	{
		uint32_t* instrs = fun_plt;
                uint32_t off_val = instrs[1] & ((1 << 26) - 1);
                int64_t off = ((int64_t)off_val) << (64 - 26) >> (64 - 26);
                off <<= 2;
                start = ((void*)&instrs[1]) + off;
	}
	for (i = 0; i < 0x1000; i+=4) {
		char buf[0x100];
		snprintf(buf, sizeof(buf), "%ps", start + i);
		pr_info("at %d: %s\n", i, buf);
		if (strcmp(buf, "kallsyms_lookup_name") == 0) {
			return start + i;
		}
	}
	return NULL;
}
