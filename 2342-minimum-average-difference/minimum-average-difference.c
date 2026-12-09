int minimumAverageDifference(int* nums, int numsSize) {
    long long totalSum = 0;
    long long prefixSum = 0;
    long long minDiff = LLONG_MAX;
    int ans = 0;

    // Calculate total sum
    for (int i = 0; i < numsSize; i++) {
        totalSum += nums[i];
    }

    for (int i = 0; i < numsSize; i++) {
        prefixSum += nums[i];

        long long leftAvg = prefixSum / (i + 1);

        long long rightAvg = 0;
        if (i != numsSize - 1) {
            rightAvg = (totalSum - prefixSum) / (numsSize - i - 1);
        }

        long long diff = llabs(leftAvg - rightAvg);

        if (diff < minDiff) {
            minDiff = diff;
            ans = i;
        }
    }

    return ans;
}