variable "profile" {
  description = "Dedicated Minikube profile name; keep this different from your default profile."
  type        = string
  default     = "my-work-tf"
}

variable "node_count" {
  description = "Total number of Kubernetes nodes, including the control-plane node."
  type        = number
  default     = 2
  validation {
    condition     = var.node_count >= 1 && var.node_count <= 3
    error_message = "For this laptop learning setup, node_count must be between 1 and 3."
  }
}

variable "driver" {
  description = "Minikube driver used to create the local nodes."
  type        = string
  default     = "docker"
  validation {
    condition     = var.driver == "docker"
    error_message = "This project is configured for the Docker driver."
  }
}

variable "cpus" {
  description = "CPUs allocated to each Minikube node."
  type        = number
  default     = 2
}

variable "memory" {
  description = "Memory in MiB allocated to each Minikube node."
  type        = number
  default     = 2048
}
