
async function id_of_n(n: number, fname: string): Promise<number> {
  let acc: number = n;
  let input = await Bun.file(fname).text()
  input.split("\n").forEach((l: string) => {
    let parts = l.split(" ");
    let newlinearr = [];
    if (parts[5] == "if") {
      newlinearr[0] = parts[0];
      newlinearr[1] = parts[1];
      newlinearr[2] = parts[6];
      newlinearr[3] = parts[7];
      newlinearr[4] = parts[8];
      newlinearr[5] = "?";
      newlinearr[6] = parts[2];
      newlinearr[7] = parts[3];
      newlinearr[8] = parts[4];
      newlinearr[9] = ":";
      newlinearr[10] = "acc";


      let newlinestr = newlinearr.join(" ");
      eval(newlinestr);
      console.log(`acc after ${newlinestr}: ${acc}`)
    } else {
      eval(l)
      console.log(`acc after ${l}: ${acc}`)
    }
  })

  console.log(acc)
  return acc;
}


async function id_of_n_reverse(expected_n: number, fname: string): Promise<number> {
  let input = await Bun.file(fname).text();
  let instructions = input.trim().split(/\r?\n/).map((l) => {
    let larr = l.trim().split(/\s+/);
    let add = larr[3] == "+";

    return {
      add,
      operand: Number(add ? larr[4] : larr[2]),
      less: larr[7] == "<",
      threshold: larr[5] == "if" ? Number(larr[8]) : null,
    };
  });

  // Inclusive outer bounds for acc before each instruction.
  let bounds: [number, number][] = [];
  bounds[instructions.length] = [expected_n, expected_n];

  for (let i = instructions.length - 1; i >= 0; i--) {
    let { add, operand, less, threshold } = (instructions[i] as any);
    let [skip_lo, skip_hi] = (bounds[i + 1] as any);

    let run_lo = add ? skip_lo - operand : operand - skip_hi;
    let run_hi = add ? skip_hi - operand : operand - skip_lo;

    if (threshold === null) {
      bounds[i] = [run_lo, run_hi];
    } else {
      if (less) {
        run_hi = Math.min(run_hi, threshold - 1);
        skip_lo = Math.max(skip_lo, threshold);
      } else {
        run_lo = Math.max(run_lo, threshold + 1);
        skip_hi = Math.min(skip_hi, threshold);
      }

      if (run_lo > run_hi) {
        bounds[i] = [skip_lo, skip_hi];
      } else if (skip_lo > skip_hi) {
        bounds[i] = [run_lo, run_hi];
      } else {
        bounds[i] = [Math.min(run_lo, skip_lo), Math.max(run_hi, skip_hi)];
      }
    }
  }

  let memo = instructions.map(() => new Map<string, number>());

  function count(i: number, lo: number, hi: number): number {
    lo = Math.max(lo, bounds[i][0]);
    hi = Math.min(hi, bounds[i][1]);

    if (lo > hi) return 0;
    if (i == instructions.length) return 1;

    let key = `${lo},${hi}`;
    let cached = memo[i].get(key);
    if (cached !== undefined) return cached;

    let { add, operand, less, threshold } = instructions[i];
    let run_lo = lo;
    let run_hi = hi;
    let total = 0;

    if (threshold !== null) {
      if (less) {
        run_hi = Math.min(hi, threshold - 1);
        total += count(i + 1, Math.max(lo, threshold), hi);
      } else {
        run_lo = Math.max(lo, threshold + 1);
        total += count(i + 1, lo, Math.min(hi, threshold));
      }
    }

    if (run_lo <= run_hi) {
      let next_lo = add ? run_lo + operand : operand - run_hi;
      let next_hi = add ? run_hi + operand : operand - run_lo;
      total += count(i + 1, next_lo, next_hi);
    }

    memo[i].set(key, total);
    return total;
  }

  return count(0, -Infinity, Infinity);
}

await id_of_n(2026, "input1");
await id_of_n(2026, "input2");
console.log(await id_of_n_reverse(2026, "input2"));
