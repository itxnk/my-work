terraform {
  required_version = ">= 1.4.0"
}

# Dedicated profile: the existing default Minikube cluster is untouched.
resource "terraform_data" "minikube_cluster" {
  input = {
    profile    = var.profile
    node_count = var.node_count
    driver     = var.driver
    cpus       = var.cpus
    memory     = var.memory
  }

  triggers_replace = [
    var.profile,
    var.node_count,
    var.driver,
    var.cpus,
    var.memory
  ]

  provisioner "local-exec" {
    command = "minikube start -p \"${var.profile}\" --nodes=${var.node_count} --driver=${var.driver} --cpus=${var.cpus} --memory=${var.memory}"
  }

  provisioner "local-exec" {
    when    = destroy
    command = "minikube delete -p \"${self.input.profile}\""
  }
}
