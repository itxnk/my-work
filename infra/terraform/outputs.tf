output "minikube_profile" {
  description = "The dedicated Minikube profile created by Terraform."
  value       = var.profile
}

output "node_count" {
  description = "Requested Kubernetes node count."
  value       = var.node_count
}

output "next_steps" {
  description = "Commands to inspect the cluster and deploy the application with Helm."
  value       = <<-EOT
    kubectl --context=${var.profile} get nodes -o wide
    minikube image load -p ${var.profile} nk:latest
    helm upgrade --install nk-app ./helm/nk-app --kube-context ${var.profile} --namespace nk-app --create-namespace --set replicaCount=3
    kubectl --context=${var.profile} get pods -n nk-app -o wide
  EOT
}
