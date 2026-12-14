set -e
build() { #<név> <app mappa>
    echo "=== $1 ==="
    make APP_DIR="$2" BUILD_DIR="build/$1" EXTRA_CFLAGS="$3" 2>&1 | tail -n 3
}
build heartbeat app_preemtive_check
build rr     app_test_rr
build yield  app_test_yield
build prio   app_test_prio
build delay  app_test_delay
build delay_phase app_test_delay_phase
build sem    app_test_sem
build mutex  app_test_mutex
build mutex_nopi app_test_mutex -DUSE_SEM
build queue  app_test_queue
