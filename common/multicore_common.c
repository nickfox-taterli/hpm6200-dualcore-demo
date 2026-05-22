#include <stdio.h>
#include "hpm_soc_ip.h"
#include "hpm_sysctl_drv.h"
#include "hpm_misc.h"
#include "multicore_common.h"

void multicore_release_cpu(uint8_t cpu_id, uint32_t start_addr)
{
    HPM_SYSCTL->CPU[cpu_id].LP |= SYSCTL_CPU_LP_HALT_MASK;
    HPM_SYSCTL->RESET[cpu_id + 1].CONTROL |= SYSCTL_RESET_CONTROL_RESET_MASK;
    while (HPM_SYSCTL->RESET[cpu_id + 1].CONTROL & SYSCTL_RESET_CONTROL_RESET_MASK) {
    }

    printf("Releasing core%d at 0x%08x\n", cpu_id, start_addr);
    sysctl_set_cpu_entry(HPM_SYSCTL, cpu_id, start_addr);
    sysctl_release_cpu(HPM_SYSCTL, cpu_id);
    printf("Core%d released\n", cpu_id);
}
