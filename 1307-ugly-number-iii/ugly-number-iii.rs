
impl Solution {
    pub fn nth_ugly_number(n: i32, a: i32, b: i32, c: i32) -> i32 {

        fn gcd(a: i64, b: i64) -> i64 {
            if b == 0 {
                a
            } else {
                gcd(b, a % b)
            }
        }

        fn lcm(a: i64, b: i64) -> i64 {
            (a / gcd(a, b)) * b
        }

        let (a, b, c) = (a as i64, b as i64, c as i64);

        let ab = lcm(a, b);
        let bc = lcm(b, c);
        let ac = lcm(a, c);
        let abc = lcm(ab, c);

        let count = |x: i64| -> i64 {
            x / a + x / b + x / c
            - x / ab - x / bc - x / ac
            + x / abc
        };

        let (mut low, mut high) = (1i64, 2_000_000_000i64);

        while low < high {
            let mid = low + (high - low) / 2;

            if count(mid) >= n as i64 {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        low as i32
    }
}
