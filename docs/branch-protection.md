# Protecting the main branch

## Policy

The `main` branch is the stable integration branch. Direct pushes, force pushes and branch deletion are not allowed. All code, build configuration and documentation changes must enter `main` through pull requests.

## Recommended GitHub settings

Open the repository settings:

1. Go to **Settings → Rules → Rulesets**, or **Settings → Branches → Add branch protection rule**.
2. Target the branch named `main`.
3. Configure the following protections.

| Setting | Recommended value | Purpose |
|---|---|---|
| Require a pull request before merging | On | Keep changes reviewable |
| Required approvals | 1, where a reviewer is available | Catch regressions before merge |
| Dismiss stale approvals | On | Re-review changes after new commits |
| Require conversation resolution | On | Resolve review comments |
| Require status checks to pass | On | Prevent merging a failing build |
| Required status check | `build` | AURELIA Linux build job |
| Block force pushes | On | Preserve branch history |
| Block branch deletion | On | Protect the integration branch |
| Bypass list / bypass actors | Empty | Avoid routine administrator bypass |

If using classic branch protection, enable **Do not allow bypassing the above settings** when available.

## Pull request process

1. Create a branch from the latest `main`.
2. Make one focused code, build or documentation change.
3. Configure and build the application locally.
4. Open a pull request targeting `main`.
5. Review the changes and resolve all conversations.
6. Wait for the `build` status check to pass.
7. Merge the pull request when the change is ready.

## Verification

After saving the rules, verify them in **Settings → Rules → Rulesets** or **Settings → Branches**. A direct push to `main` should be rejected, and a pull request with a failing build should not be mergeable.

## Current configuration note

The repository contents can document this policy, but branch protection is a repository-level GitHub setting. The connected GitHub integration previously could not fully verify or change the classic branch-protection settings. Check the repository settings directly and do not assume a rule is active until GitHub shows it as enabled.
