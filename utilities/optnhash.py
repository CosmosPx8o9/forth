FLAGS: tuple[str] = ("-no-repl", "-file", "-load-dict")

def calc_hash(s, seed, mod):
    h = seed
    for ch in s:
        h = (h * 31 + ord(ch)) & 0xFFFFFFFF
    return h % mod

for table_size in range(len(FLAGS), len(FLAGS) * 4):
    for seed in range(1, 10_000):
        hashes = [calc_hash(f, seed, table_size) for f in FLAGS]
        if (len(set(hashes)) == len(FLAGS)):
            print(f"#define TABLE_SIZE {table_size}")
            print(f"#define HASH_SEED {seed}\n")

            table = ["NULL"] * table_size
            for f, h in zip(FLAGS, hashes):
                table[h] = f'"{f}"'

            print("static const char *FLAG_TABLE[TABLE_SIZE] = {")
            for i, item in enumerate(table):
                print(f"\t{item}, // {i}")
            print("};")
            exit(0)
