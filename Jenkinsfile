pipeline {
  agent any

  options {
    timestamps()
    ansiColor('xterm')
    buildDiscarder(logRotator(numToKeepStr: '20'))
    timeout(time: 20, unit: 'MINUTES')
  }

  environment {
    IDF_PATH = "/opt/esp-idf"
    REPORT_DIR = "reports"
  }

  stages {
    stage('Checkout') {
      steps {
        deleteDir()
        checkout scm
        sh 'mkdir -p ${REPORT_DIR}'
      }
    }

    stage('Lint') {
      steps {
        sh 'echo "run clang-format / cppcheck here"'
      }
    }

    stage('Build (stub)') {
      steps {
        sh '''
          if [ -d "$IDF_PATH" ]; then
            . $IDF_PATH/export.sh
            idf.py build || true
          else
            echo "idf not present, skipping"
          fi
        '''
      }
    }
  }

  post {
    always {
      archiveArtifacts artifacts: '${REPORT_DIR}/**/*', fingerprint: true, onlyIfSuccessful: false
    }
  }
}
