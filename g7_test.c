#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>

#define SYS_g7_procinfo     463
#define SYS_g7_info         464
#define SYS_g7_procinfo_pid 465

struct g7_procinfo {
	int pid;
	int ppid;
	unsigned int uid;
	unsigned int gid;
	char comm[16];
	long nice;
};

struct g7_groupinfo {
	int group;
	int time_slice_ms;
	int mem_threshold_mb;
	int dev_buffer_kb;
	char os_name[16];
};

int main(void)
{
	struct g7_procinfo p;
	struct g7_groupinfo g;
	long ret;

	printf("=== JugarOS Group 7 Syscall Tests ===\n\n");

	ret = syscall(SYS_g7_procinfo, &p);
	printf("[1] g7_procinfo(self) -> ret=%ld\n", ret);
	if (ret == 0) {
		printf("    PID=%d PPID=%d UID=%u GID=%u COMM=%s NICE=%ld\n",
		       p.pid, p.ppid, p.uid, p.gid, p.comm, p.nice);
	} else {
		printf("    errno=%d (%s)\n", errno, strerror(errno));
	}

	ret = syscall(SYS_g7_info, &g);
	printf("\n[2] g7_info() -> ret=%ld\n", ret);
	if (ret == 0) {
		printf("    OS=%s Group=%d TimeSlice=%dms MemThresh=%dMB DevBuf=%dKB\n",
		       g.os_name, g.group, g.time_slice_ms, g.mem_threshold_mb, g.dev_buffer_kb);
	} else {
		printf("    errno=%d (%s)\n", errno, strerror(errno));
	}

	ret = syscall(SYS_g7_procinfo_pid, 1, &p);
	printf("\n[3] g7_procinfo_pid(1) -> ret=%ld\n", ret);
	if (ret == 0) {
		printf("    PID=%d PPID=%d UID=%u GID=%u COMM=%s NICE=%ld\n",
		       p.pid, p.ppid, p.uid, p.gid, p.comm, p.nice);
	} else {
		printf("    errno=%d (%s)\n", errno, strerror(errno));
	}

	ret = syscall(SYS_g7_procinfo_pid, 0, &p);
	printf("\n[4] g7_procinfo_pid(0) [expect -1 / EINVAL] -> ret=%ld errno=%d (%s)\n",
	       ret, errno, strerror(errno));

	ret = syscall(SYS_g7_procinfo_pid, 999999, &p);
	printf("[5] g7_procinfo_pid(999999) [expect -1 / ESRCH] -> ret=%ld errno=%d (%s)\n",
	       ret, errno, strerror(errno));

	ret = syscall(SYS_g7_procinfo, NULL);
	printf("[6] g7_procinfo(NULL) [expect -1 / EFAULT] -> ret=%ld errno=%d (%s)\n",
	       ret, errno, strerror(errno));

	ret = syscall(SYS_g7_info, NULL);
	printf("[7] g7_info(NULL) [expect -1 / EFAULT] -> ret=%ld errno=%d (%s)\n",
	       ret, errno, strerror(errno));

	ret = syscall(SYS_g7_procinfo_pid, 1, NULL);
	printf("[8] g7_procinfo_pid(1, NULL) [expect -1 / EFAULT] -> ret=%ld errno=%d (%s)\n",
	       ret, errno, strerror(errno));

	return 0;
}
