// SPDX-License-Identifier: GPL-2.0
#include <linux/kernel.h>
#include <linux/syscalls.h>
#include <linux/sched.h>
#include <linux/sched/task.h>
#include <linux/cred.h>
#include <linux/uaccess.h>
#include <linux/pid.h>
#include <linux/rcupdate.h>
#include <linux/string.h>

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

static void fill_g7_procinfo(struct task_struct *task, struct g7_procinfo *kinfo)
{
	const struct cred *cred;

	kinfo->pid = task_tgid_vnr(task);
	kinfo->ppid = task_ppid_nr(task);

	rcu_read_lock();
	cred = __task_cred(task);
	kinfo->uid = from_kuid_munged(current_user_ns(), cred->uid);
	kinfo->gid = from_kgid_munged(current_user_ns(), cred->gid);
	rcu_read_unlock();

	strscpy(kinfo->comm, task->comm, sizeof(kinfo->comm));
	kinfo->nice = task_nice(task);
}

SYSCALL_DEFINE1(g7_procinfo, struct g7_procinfo __user *, info)
{
	struct g7_procinfo kinfo;

	if (!info)
		return -EFAULT;

	fill_g7_procinfo(current, &kinfo);

	if (copy_to_user(info, &kinfo, sizeof(kinfo)))
		return -EFAULT;

	return 0;
}

SYSCALL_DEFINE1(g7_info, struct g7_groupinfo __user *, info)
{
	struct g7_groupinfo kinfo;

	if (!info)
		return -EFAULT;

	kinfo.group = 7;
	kinfo.time_slice_ms = 200;
	kinfo.mem_threshold_mb = 80;
	kinfo.dev_buffer_kb = 4;
	strscpy(kinfo.os_name, "JugarOS", sizeof(kinfo.os_name));

	if (copy_to_user(info, &kinfo, sizeof(kinfo)))
		return -EFAULT;

	return 0;
}

SYSCALL_DEFINE2(g7_procinfo_pid, pid_t, pid, struct g7_procinfo __user *, info)
{
	struct task_struct *task;
	struct g7_procinfo kinfo;

	if (!info)
		return -EFAULT;

	if (pid <= 0)
		return -EINVAL;

	rcu_read_lock();
	task = find_task_by_vpid(pid);
	if (!task) {
		rcu_read_unlock();
		return -ESRCH;
	}
	get_task_struct(task);
	rcu_read_unlock();

	fill_g7_procinfo(task, &kinfo);
	put_task_struct(task);

	if (copy_to_user(info, &kinfo, sizeof(kinfo)))
		return -EFAULT;

	return 0;
}
